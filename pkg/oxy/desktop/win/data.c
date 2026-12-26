// The app's data folder: `%LOCALAPPDATA%\<id>`. Under `oxy test`, it is in the folder that OXY_TEST names, and each test has
// its own, so that tests never change what the installed app has saved.
#include "desktop.h"
#include "../data.h"
#include <share.h>
#include <shlobj.h>

static wchar_t *base_folder(void) {
    static ULONGLONG start; // when this process first asked, because a later process can have the same number
    DWORD room = GetEnvironmentVariableW(L"OXY_TEST", NULL, 0);
    if (room) {
        wchar_t *out = calloc(room + 40, sizeof *out);
        if (!start) start = GetTickCount64();
        if (out) swprintf_s(out + GetEnvironmentVariableW(L"OXY_TEST", out, room), 40, L"\\%lu-%llu", GetCurrentProcessId(), start);
        return out;
    }
    PWSTR known = NULL;
    wchar_t *out = SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &known)) ? _wcsdup(known) : NULL;
    CoTaskMemFree(known);
    return out;
}

static wchar_t *path_of(const char *id, const char *name, bool make) {
    wchar_t *base = base_folder(), *folder = NULL, *path = NULL, *app = oxy_desktop_to_wide((const uint8_t *)id, strlen(id)), *file = oxy_desktop_to_wide((const uint8_t *)name, strlen(name));
    if (app && file && base) {
        size_t room = wcslen(base) + wcslen(app) + wcslen(file) + 3;
        folder = calloc(room, sizeof *folder), path = calloc(room, sizeof *path);
        if (folder && path) {
            swprintf_s(folder, room, L"%ls\\%ls", base, app), swprintf_s(path, room, L"%ls\\%ls", folder, file);
            if (make) SHCreateDirectoryExW(NULL, folder, NULL);
        }
    }
    free(base), free(folder), free(app), free(file);
    return path;
}

// Windows refuses a file for a moment while another copy of the app reads or replaces it. Waits then, at most a second.
static bool wait_for_other(DWORD code, int *turns) {
    if ((code != ERROR_ACCESS_DENIED && code != ERROR_SHARING_VIOLATION) || ++*turns > 100) return false;
    Sleep(10);
    return true;
}

// Windows does not replace a file in one step: for a moment it is not there, and then the app would start without its
// settings. So no copy of the app looks for a file while another one replaces it.
static HANDLE take_turn(const char *id) {
    wchar_t *app = oxy_desktop_to_wide((const uint8_t *)id, strlen(id)), name[MAX_PATH];
    _snwprintf_s(name, MAX_PATH, _TRUNCATE, L"oxy-data-%ls", app ? app : L"");
    free(app);
    HANDLE turn = CreateMutexW(NULL, FALSE, name);
    if (turn) WaitForSingleObject(turn, 1000);
    return turn;
}

static DWORD end_turn(HANDLE turn) {
    DWORD code = GetLastError();
    if (turn) ReleaseMutex(turn), CloseHandle(turn);
    return code;
}

FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode) {
    wchar_t *path = path_of(id, name, *mode != 'r');
    FILE *f = NULL;
    int turns = 0;
    DWORD code;
    do {
        HANDLE turn = take_turn(id);
        f = path ? _wfsopen(path, *mode == 'r' ? L"rb" : *mode == 'w' ? L"wb" : L"ab", *mode == 'r' ? _SH_DENYNO : _SH_DENYWR) : NULL;
        code = end_turn(turn);
    } while (path && !f && wait_for_other(code, &turns));
    free(path);
    return f;
}

bool oxy_desktop_has_data(const char *id, const char *name) {
    wchar_t *path = path_of(id, name, false);
    HANDLE turn = take_turn(id);
    bool there = path && GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
    end_turn(turn);
    free(path);
    return there;
}

int32_t oxy_desktop_delete_data(const char *id, const char *name) {
    wchar_t *path = path_of(id, name, false);
    DWORD code = !path ? ERROR_NOT_ENOUGH_MEMORY : DeleteFileW(path) ? 0 : GetLastError();
    free(path);
    return code == ERROR_FILE_NOT_FOUND || code == ERROR_PATH_NOT_FOUND ? 0 : (int32_t)code;
}

bool oxy_desktop_replace_data(const char *id, const char *from, const char *to) {
    wchar_t *old = path_of(id, from, false), *new = path_of(id, to, false);
    bool good = false;
    int turns = 0;
    DWORD code;
    do {
        HANDLE turn = take_turn(id);
        good = old && new && MoveFileExW(old, new, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        code = end_turn(turn);
    } while (old && new && !good && wait_for_other(code, &turns));
    free(old), free(new);
    return good;
}
