// The app's data folder: `%LOCALAPPDATA%\<id>`.
#include "desktop.h"
#include "../data.h"
#include <shlobj.h>

static wchar_t *path_of(const char *id, const char *name, bool make) {
    PWSTR base = NULL;
    wchar_t *folder = NULL, *path = NULL, *app = oxy_desktop_to_wide((const uint8_t *)id, strlen(id)), *file = oxy_desktop_to_wide((const uint8_t *)name, strlen(name));
    if (app && file && SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &base))) {
        size_t room = wcslen(base) + wcslen(app) + wcslen(file) + 3;
        folder = calloc(room, sizeof *folder), path = calloc(room, sizeof *path);
        if (folder && path) {
            swprintf_s(folder, room, L"%ls\\%ls", base, app), swprintf_s(path, room, L"%ls\\%ls", folder, file);
            if (make) SHCreateDirectoryExW(NULL, folder, NULL);
        }
    }
    CoTaskMemFree(base);
    free(folder), free(app), free(file);
    return path;
}

FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode) {
    wchar_t *path = path_of(id, name, *mode != 'r');
    FILE *f = NULL;
    if (path && _wfopen_s(&f, path, *mode == 'r' ? L"rb" : *mode == 'w' ? L"wb" : L"ab")) f = NULL;
    free(path);
    return f;
}

// Returns 0, also when there is no such file, or an error code.
int32_t oxy_desktop_delete_data(const char *id, const char *name) {
    wchar_t *path = path_of(id, name, false);
    DWORD code = !path ? ERROR_NOT_ENOUGH_MEMORY : DeleteFileW(path) ? 0 : GetLastError();
    free(path);
    return code == ERROR_FILE_NOT_FOUND || code == ERROR_PATH_NOT_FOUND ? 0 : (int32_t)code;
}

bool oxy_desktop_replace_data(const char *id, const char *from, const char *to) {
    wchar_t *old = path_of(id, from, false), *new = path_of(id, to, false);
    bool good = old && new && MoveFileExW(old, new, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    free(old), free(new);
    return good;
}
