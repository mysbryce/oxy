// What the window can know about the app that it installs. The answers are in the installer for Windows.
#include "installer.h"
#include <shellapi.h>
#include <shlobj.h>

bool oxy_installer_ask(const wchar_t *query, wchar_t *out, DWORD room) {
    wchar_t path[MAX_PATH * 2];
    MSIHANDLE database = 0, view = 0, row = 0;
    out[0] = 0;
    bool good = oxy_installer_find_msi(path, ARRAYSIZE(path)) && !MsiOpenDatabaseW(path, MSIDBOPEN_READONLY, &database) &&
        !MsiDatabaseOpenViewW(database, query, &view) && !MsiViewExecute(view, 0) && !MsiViewFetch(view, &row) && !MsiRecordGetStringW(row, 1, out, &room);
    if (row) MsiCloseHandle(row);
    if (view) MsiCloseHandle(view);
    if (database) MsiCloseHandle(database);
    return good;
}

// Returns the length of the text: the app's name, version or maker.
int32_t oxy_installer_about(uint32_t which, uint8_t *out, size_t room) {
    static const wchar_t *const queries[] = {
        L"SELECT `Value` FROM `Property` WHERE `Property` = 'ProductName'",
        L"SELECT `Value` FROM `Property` WHERE `Property` = 'ProductVersion'",
        L"SELECT `Value` FROM `Property` WHERE `Property` = 'Manufacturer'",
    };
    static const wchar_t *const preview[] = {L"My app", L"1.0.0", L""};
    wchar_t text[300];
    if (which > 2) return 0;
    if (!oxy_installer_ask(queries[which], text, ARRAYSIZE(text))) wcscpy(text, preview[which]);
    int len = WideCharToMultiByte(CP_UTF8, 0, text, (int)wcslen(text), (char *)out, (int)room, NULL, NULL);
    return len > 0 ? len : 0;
}

// Names in the installer have a short form too: `F0|my-app.exe`.
static const wchar_t *long_name(const wchar_t *name) {
    const wchar_t *bar = wcschr(name, L'|');
    return bar ? bar + 1 : name;
}

// Starts the app that is installed now.
void oxy_installer_open(void) {
    wchar_t folder[300], program[300], home[MAX_PATH * 2], path[MAX_PATH * 2];
    PWSTR data = NULL;
    if (oxy_installer_ask(L"SELECT `DefaultDir` FROM `Directory` WHERE `Directory` = 'App'", folder, ARRAYSIZE(folder)) &&
        oxy_installer_ask(L"SELECT `FileName` FROM `File` WHERE `File` = 'F0'", program, ARRAYSIZE(program)) &&
        SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &data)) &&
        swprintf_s(home, ARRAYSIZE(home), L"%ls\\Programs\\%ls", data, long_name(folder)) > 0 &&
        swprintf_s(path, ARRAYSIZE(path), L"%ls\\%ls", home, long_name(program)) > 0) {
        SetEnvironmentVariableW(L"OXY_SETUP", NULL), SetEnvironmentVariableW(L"OXY_UPDATE", NULL);
        // Without a folder of its own, the app would hold the installer's, which has to go away.
        ShellExecuteW(NULL, NULL, path, NULL, home, SW_SHOWNORMAL);
    }
    CoTaskMemFree(data);
}
