// The link that started the app, and how it gets to the app that is open already.
#include "../link.h"
#include <windows.h>
#include <shellapi.h>
#include <string.h>

bool oxy_window_argument(char *out, size_t room) {
    int n = 0;
    LPWSTR *all = CommandLineToArgvW(GetCommandLineW(), &n);
    bool good = all && n > 1 && WideCharToMultiByte(CP_UTF8, 0, all[1], -1, out, (int)room, NULL, NULL) > 0;
    LocalFree(all);
    return good;
}

// The mailbox of the other app has the name of its links as its title.
void oxy_window_forward_link(void) {
    char link[4096];
    wchar_t title[128];
    if (!oxy_window_scheme() || !oxy_window_argument(link, sizeof link) || !oxy_window_is_link(link)) return;
    MultiByteToWideChar(CP_UTF8, 0, oxy_window_scheme(), -1, title, ARRAYSIZE(title));
    HWND other = NULL;
    DWORD process = 0;
    do { // this program has one too
        other = FindWindowExW(HWND_MESSAGE, other, L"OxyMailbox", title);
        if (other) GetWindowThreadProcessId(other, &process);
    } while (other && process == GetCurrentProcessId());
    COPYDATASTRUCT data = {.cbData = (DWORD)strlen(link) + 1, .lpData = link};
    if (other) SendMessageTimeoutW(other, WM_COPYDATA, 0, (LPARAM)&data, SMTO_ABORTIFHUNG, 5000, NULL);
}
