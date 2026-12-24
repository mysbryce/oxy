// Opens the one file that people download. It is this program, with the installer for Windows and the window's page inside.
#include "installer.h"
#include <shellapi.h>
#include <shlobj.h>

static const wchar_t KIND[] = L"OXYFILE"; // `oxy build` adds the files under this name, numbered from 1

bool oxy_installer_find_msi(wchar_t *path, DWORD room) {
    DWORD n = GetModuleFileNameW(NULL, path, room);
    wchar_t *slash = n && n < room ? wcsrchr(path, L'\\') : NULL;
    if (!slash || (size_t)(slash - path) + 10 > room) return false;
    wcscpy(slash + 1, L"app.msi");
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

// A file starts with its name, such as `page/index.html`, and a zero.
static bool write_file(const wchar_t *folder, HRSRC found) {
    const wchar_t *name = LockResource(LoadResource(NULL, found));
    DWORD size = SizeofResource(NULL, found);
    size_t letters = name ? wcsnlen(name, size / sizeof *name) : 0, head = (letters + 1) * sizeof *name;
    wchar_t path[MAX_PATH * 2];
    if (!letters || head > size || wcsstr(name, L"..") || wcschr(name, L':') || swprintf_s(path, ARRAYSIZE(path), L"%ls\\%ls", folder, name) < 0) return false;
    for (wchar_t *at = path + wcslen(folder) + 1; *at; at++) {
        if (*at != L'/') continue;
        *at = 0;
        CreateDirectoryW(path, NULL);
        *at = L'\\';
    }
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    DWORD written = 0;
    bool good = file != INVALID_HANDLE_VALUE && WriteFile(file, (const char *)name + head, size - (DWORD)head, &written, NULL) && written == size - head;
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    return good;
}

// The webview's browser ends a moment after the window, so this tries for some seconds.
static void delete_folder(const wchar_t *folder) {
    wchar_t list[MAX_PATH * 2] = {0}; // it ends with two zeros
    if (wcscpy_s(list, ARRAYSIZE(list) - 1, folder)) return;
    SHFILEOPSTRUCTW work = {.wFunc = FO_DELETE, .pFrom = list, .fFlags = FOF_NO_UI};
    for (int tries = 0; tries < 20 && GetFileAttributesW(folder) != INVALID_FILE_ATTRIBUTES; tries++) {
        if (SHFileOperationW(&work)) Sleep(250);
    }
}

// Starts the unpacked program and waits until its window closes.
static bool run(const wchar_t *program, const wchar_t *folder) {
    STARTUPINFOW how = {.cb = sizeof how};
    PROCESS_INFORMATION child = {0};
    if (!CreateProcessW(program, NULL, NULL, NULL, FALSE, 0, NULL, folder, &how, &child)) return false;
    AllowSetForegroundWindow(child.dwProcessId);
    WaitForSingleObject(child.hProcess, INFINITE);
    CloseHandle(child.hThread), CloseHandle(child.hProcess);
    return true;
}

// False when this program shows the window now. `id` names the folder where the window keeps its data, which goes away again.
bool oxy_installer_unpack(const uint8_t *id, size_t len) {
    if (!FindResourceW(NULL, MAKEINTRESOURCEW(1), KIND) || GetEnvironmentVariableW(L"OXY_SETUP", NULL, 0)) return false;
    wchar_t temp[MAX_PATH], folder[MAX_PATH], program[MAX_PATH], self[MAX_PATH * 2], name[128] = {0};
    GetTempPathW(MAX_PATH, temp);
    bool made = GetModuleFileNameW(NULL, self, ARRAYSIZE(self)) < ARRAYSIZE(self) &&
        swprintf_s(folder, MAX_PATH, L"%lsoxy-setup-%lx-%llx", temp, GetCurrentProcessId(), GetTickCount64()) > 0 &&
        swprintf_s(program, MAX_PATH, L"%ls\\setup.exe", folder) > 0 && CreateDirectoryW(folder, NULL), good = made;
    HRSRC found = NULL;
    for (int i = 1; good && (found = FindResourceW(NULL, MAKEINTRESOURCEW(i), KIND)); i++) good = write_file(folder, found);
    SetEnvironmentVariableW(L"OXY_SETUP", L"1");
    good = good && CopyFileW(self, program, TRUE) && run(program, folder);
    if (!good) MessageBoxW(NULL, L"The installer could not unpack itself. Is the disk full?", L"Setup", MB_ICONERROR);
    if (made) delete_folder(folder);

    PWSTR data = NULL;
    MultiByteToWideChar(CP_UTF8, 0, (const char *)id, (int)min(len, 100), name, 127);
    // Only the installer's own data. A developer who gives this window the `id` of the app keeps the person's files.
    size_t n = wcslen(name);
    if (n > 6 && !wcscmp(name + n - 6, L"-setup") && SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &data)) && swprintf_s(folder, MAX_PATH, L"%ls\\%ls", data, name) > 0) delete_folder(folder);
    CoTaskMemFree(data);
    return true;
}
