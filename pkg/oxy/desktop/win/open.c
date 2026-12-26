// Opens a link or a file in the program that the person chose for it.
#include "desktop.h"
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>

static int32_t open_with(const wchar_t *target) {
    INT_PTR result = (INT_PTR)ShellExecuteW(oxy_desktop_window(), L"open", target, NULL, NULL, SW_SHOWNORMAL);
    return result > 32 ? 0 : (int32_t)result + 1; // 0 means that Windows had no memory
}

// Blood has checked that this is a web or mail address.
int32_t oxy_desktop_open_link(const uint8_t *link, size_t len) {
    wchar_t *target = oxy_desktop_to_wide(link, len);
    int32_t code = target ? open_with(target) : 1;
    free(target);
    return code;
}

// Whether opening a file with this ending runs it. Windows does not count the ones in the list, nor `.exe::$DATA`.
static bool is_program(const wchar_t *ending) {
    static const wchar_t *const MORE[] = {L".py", L".pyw", L".pyz", L".jar", L".rb", L".sh", L".ahk", L".application", L".appinstaller", L".appx", L".appxbundle", L".msix", L".msixbundle", L".search-ms"};
    for (size_t i = 0; i < ARRAYSIZE(MORE); i++) if (!_wcsicmp(ending, MORE[i])) return true;
    return wcschr(ending, L':') || AssocIsDangerous(ending); // it also refuses a file without an ending
}

// Selects a file in the Explorer. Returns -1 when nothing is there.
int32_t oxy_desktop_reveal(const uint8_t *path, size_t len) {
    wchar_t *text = oxy_desktop_to_wide(path, len), *full = NULL;
    DWORD room = text && *text ? GetFullPathNameW(text, 0, NULL, NULL) : 0;
    if (room) full = calloc(room, sizeof *full);
    int32_t code = -1;
    if (full && GetFullPathNameW(text, room, full, NULL) && GetFileAttributesW(full) != INVALID_FILE_ATTRIBUTES) {
        HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
        ITEMIDLIST *item = ILCreateFromPathW(full);
        HRESULT hr = item ? SHOpenFolderAndSelectItems(item, 0, NULL, 0) : E_FAIL;
        code = SUCCEEDED(hr) ? 0 : hr & 0xFFFF ? hr & 0xFFFF : 1;
        ILFree(item);
        if (SUCCEEDED(com)) CoUninitialize();
    }
    free(text), free(full);
    return code;
}

// Returns -1 when nothing is there, or when it is a program or a script: opening one would run it.
int32_t oxy_desktop_open_path(const uint8_t *path, size_t len) {
    wchar_t *text = oxy_desktop_to_wide(path, len), *full = NULL;
    DWORD room = text && *text ? GetFullPathNameW(text, 0, NULL, NULL) : 0;
    if (room) full = calloc(room + 1, sizeof *full);
    int32_t code = -1;
    if (full && GetFullPathNameW(text, room, full, NULL)) {
        DWORD kind = GetFileAttributesW(full);
        bool folder = kind != INVALID_FILE_ATTRIBUTES && kind & FILE_ATTRIBUTE_DIRECTORY;
        if (folder && full[wcslen(full) - 1] != L'\\') wcscat_s(full, room + 1, L"\\"); // without it, Windows can run `name.exe` next to the folder `name`
        if (kind != INVALID_FILE_ATTRIBUTES && (folder || !is_program(PathFindExtensionW(full)))) code = open_with(full);
    }
    free(text), free(full);
    return code;
}
