// Puts files into a program, where `oxy.installer` finds them again.
#include "cli.h"

int32_t oxy_cli_enter_side(void) { return SetCurrentDirectoryW(L"src-oxy") ? 0 : -1; }

int32_t oxy_cli_own_path(uint8_t *out, size_t room) {
    wchar_t path[1024];
    DWORD n = GetModuleFileNameW(NULL, path, ARRAYSIZE(path));
    return n && n < ARRAYSIZE(path) ? WideCharToMultiByte(CP_UTF8, 0, path, (int)n, (char *)out, (int)room, NULL, NULL) : 0;
}

// A file inside starts with its name and a zero.
static DWORD add_file(HANDLE change, WORD number, const wchar_t *name, const wchar_t *path) {
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (file == INVALID_HANDLE_VALUE) return GetLastError();
    DWORD size = GetFileSize(file, NULL), head = (DWORD)((wcslen(name) + 1) * sizeof *name), got = 0, code = size < 0x40000000 ? ERROR_NOT_ENOUGH_MEMORY : ERROR_FILE_TOO_LARGE;
    uint8_t *data = size < 0x40000000 ? malloc(head + size) : NULL;
    if (data) {
        memcpy(data, name, head);
        bool good = ReadFile(file, data + head, size, &got, NULL) && got == size && UpdateResourceW(change, L"OXYFILE", MAKEINTRESOURCEW(number), 0, data, head + size);
        code = good ? 0 : GetLastError();
    }
    CloseHandle(file), free(data);
    return code;
}

// `files` has lines that end with 0x1e. Each has the name of the file inside, 0x1f, and its path on the disk.
int32_t oxy_cli_add_files(const uint8_t *path, size_t path_len, const uint8_t *files, size_t files_len) {
    wchar_t *program = oxy_cli_to_wide(path, path_len), *text = oxy_cli_to_wide(files, files_len);
    HANDLE change = program && text ? BeginUpdateResourceW(program, FALSE) : NULL;
    DWORD code = !program || !text ? ERROR_NOT_ENOUGH_MEMORY : change ? 0 : GetLastError();
    WORD number = 1;
    for (wchar_t *line = text; !code && line && *line; number++) {
        wchar_t *end = wcschr(line, 0x1e), *middle = wcschr(line, 0x1f);
        if (end) *end = 0;
        if (middle) *middle = 0;
        code = middle ? add_file(change, number, line, middle + 1) : ERROR_INVALID_DATA;
        line = end ? end + 1 : NULL;
    }
    if (change && !EndUpdateResourceW(change, code != 0) && !code) code = GetLastError();
    free(program), free(text);
    return (int32_t)code;
}
