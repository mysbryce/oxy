// Starts the installer of the new version.
#include "../update.h"
#include <shlobj.h>
#include <stdio.h>

// The `.msi` installs an app into `%LOCALAPPDATA%\Programs\<name>`.
bool oxy_update_is_installed(const uint8_t *name, size_t len) {
    wchar_t app[128], own[MAX_PATH * 2], want[MAX_PATH * 2];
    PWSTR data = NULL;
    int n = MultiByteToWideChar(CP_UTF8, 0, (const char *)name, (int)len, app, ARRAYSIZE(app) - 1);
    app[n] = 0;
    bool good = GetModuleFileNameW(NULL, own, ARRAYSIZE(own)) < ARRAYSIZE(own) && SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &data)) &&
        swprintf_s(want, ARRAYSIZE(want), L"%ls\\Programs\\%ls\\%ls.exe", data, app, app) > 0 && !_wcsicmp(own, want);
    CoTaskMemFree(data);
    return good;
}

// `oxy.installer` reads `OXY_UPDATE`: it waits until this app has ended, installs without a question, and opens the app again.
bool oxy_update_start(const uint8_t *name, size_t len) {
    (void)name, (void)len;
    wchar_t process[16];
    STARTUPINFOW how = {.cb = sizeof how};
    PROCESS_INFORMATION child = {0};
    if (!oxy_update_file[0]) return false;
    swprintf_s(process, ARRAYSIZE(process), L"%lu", GetCurrentProcessId());
    SetEnvironmentVariableW(L"OXY_UPDATE", process);
    bool good = CreateProcessW(oxy_update_file, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &how, &child);
    SetEnvironmentVariableW(L"OXY_UPDATE", NULL);
    oxy_update_file[0] = 0;
    if (!good) return false;
    AllowSetForegroundWindow(child.dwProcessId);
    CloseHandle(child.hThread), CloseHandle(child.hProcess);
    return true;
}
