// Finishes a program that Blood has built: no console window, the app's icon, and the name that Windows shows for it.
#include "cli.h"
#include <stdio.h>

// The header of a program says whether Windows opens a console for it: https://learn.microsoft.com/windows/win32/debug/pe-format
static bool hide_console(const wchar_t *path) {
    FILE *f = NULL;
    uint32_t header = 0, sign = 0;
    uint16_t with_window = IMAGE_SUBSYSTEM_WINDOWS_GUI;
    if (_wfopen_s(&f, path, L"r+b")) return false;
    bool good = !fseek(f, 0x3c, SEEK_SET) && fread(&header, sizeof header, 1, f) && !fseek(f, (long)header, SEEK_SET) && fread(&sign, sizeof sign, 1, f) && sign == IMAGE_NT_SIGNATURE &&
        !fseek(f, (long)(header + offsetof(IMAGE_NT_HEADERS64, OptionalHeader.Subsystem)), SEEK_SET) && fwrite(&with_window, sizeof with_window, 1, f);
    return !fclose(f) && good;
}

// Text that Windows reads as blocks inside blocks: https://learn.microsoft.com/windows/win32/menurc/vs-versioninfo
static _Alignas(4) uint8_t about[4096];
static size_t used;

static void add(const void *data, size_t len) {
    if (used + len <= sizeof about) memcpy(about + used, data, len);
    used += len;
}

static void align(void) { while (used % 4) add("", 1); }

// Starts a block and returns its place, for `end`.
static size_t start(const wchar_t *key, WORD value_len, WORD is_text) {
    align();
    size_t at = used;
    add(&(WORD[3]){0, value_len, is_text}, 6);
    add(key, (wcslen(key) + 1) * sizeof *key);
    align();
    return at;
}

static void end(size_t at) {
    if (used <= sizeof about) *(WORD *)(about + at) = (WORD)(used - at);
}

static void add_text(const wchar_t *key, const wchar_t *text) {
    size_t len = wcsnlen(text, 200), at = start(key, (WORD)(len + 1), 1);
    add(text, len * sizeof *text), add(L"", sizeof(wchar_t));
    end(at);
}

static void describe(const wchar_t *title, const wchar_t *publisher, const wchar_t *version) {
    unsigned v[3] = {0};
    swscanf_s(version, L"%u.%u.%u", &v[0], &v[1], &v[2]);
    VS_FIXEDFILEINFO fixed = {
        .dwSignature = VS_FFI_SIGNATURE, .dwStrucVersion = VS_FFI_STRUCVERSION, .dwFileOS = VOS_NT_WINDOWS32, .dwFileType = VFT_APP,
        .dwFileVersionMS = MAKELONG(v[1], v[0]), .dwFileVersionLS = MAKELONG(0, v[2]), .dwProductVersionMS = MAKELONG(v[1], v[0]), .dwProductVersionLS = MAKELONG(0, v[2]),
    };
    used = 0;
    size_t all = start(L"VS_VERSION_INFO", sizeof fixed, 0);
    add(&fixed, sizeof fixed);
    size_t texts = start(L"StringFileInfo", 0, 1), language = start(L"040904b0", 0, 1);
    add_text(L"FileDescription", title), add_text(L"ProductName", title), add_text(L"CompanyName", publisher);
    add_text(L"FileVersion", version), add_text(L"ProductVersion", version);
    end(language), end(texts);
    size_t more = start(L"VarFileInfo", 0, 1), value = start(L"Translation", 4, 0);
    add(&(WORD[2]){0x0409, 0x04b0}, 4);
    end(value), end(more), end(all);
}

// Windows takes a whole PNG file as an icon. This is the list that names the sizes, where 0 stands for 256 pixels.
#pragma pack(push, 2)
typedef struct Icons {
    WORD reserved, kind, count;
    struct { BYTE width, height, colors, unused; WORD planes, bits; DWORD size; WORD id; } all[ICON_SIZES];
} Icons;
#pragma pack(pop)

// The picture in every size that Windows shows, because its own small ones are ugly.
static HRESULT add_icons(HANDLE change, WORD language, const uint8_t *png, size_t len) {
    static const UINT sizes[ICON_SIZES] = {256, 64, 48, 32, 24, 20, 16};
    Icons list = {.kind = 1, .count = ICON_SIZES};
    for (WORD i = 0; i < ICON_SIZES; i++) {
        uint8_t *picture = NULL;
        DWORD size = 0;
        HRESULT hr = oxy_cli_scale(png, len, sizes[i], &picture, &size);
        if (SUCCEEDED(hr) && !UpdateResourceW(change, RT_ICON, MAKEINTRESOURCEW(i + 1), language, picture, size)) hr = HRESULT_FROM_WIN32(GetLastError());
        free(picture);
        if (FAILED(hr)) return hr;
        list.all[i].width = list.all[i].height = (BYTE)sizes[i];
        list.all[i].planes = 1, list.all[i].bits = 32, list.all[i].size = size, list.all[i].id = i + 1;
    }
    return UpdateResourceW(change, RT_GROUP_ICON, MAKEINTRESOURCEW(1), language, &list, sizeof list) ? S_OK : HRESULT_FROM_WIN32(GetLastError());
}

// `icon` is a PNG file, or empty. Returns 0 or an error code.
int32_t oxy_cli_finish_program(const uint8_t *path, size_t path_len, const uint8_t *icon, size_t icon_len, const uint8_t *title, size_t title_len, const uint8_t *publisher, size_t publisher_len, const uint8_t *version, size_t version_len) {
    wchar_t *file = oxy_cli_to_wide(path, path_len), *name = oxy_cli_to_wide(title, title_len), *maker = oxy_cli_to_wide(publisher, publisher_len), *number = oxy_cli_to_wide(version, version_len);
    int32_t code = ERROR_BAD_EXE_FORMAT;
    if (file && name && maker && number && hide_console(file)) {
        describe(name, maker, number);
        HANDLE change = used <= sizeof about ? BeginUpdateResourceW(file, FALSE) : NULL;
        const WORD language = MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US);
        bool good = change && UpdateResourceW(change, RT_VERSION, MAKEINTRESOURCEW(1), language, about, (DWORD)used);
        HRESULT icons = good && icon_len ? add_icons(change, language, icon, icon_len) : S_OK;
        if (good && FAILED(icons)) code = icons;
        else code = good && EndUpdateResourceW(change, FALSE) ? 0 : (int32_t)GetLastError();
        if (change && (!good || FAILED(icons))) EndUpdateResourceW(change, TRUE);
    }
    free(file), free(name), free(maker), free(number);
    return code;
}
