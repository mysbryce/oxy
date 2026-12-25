// The link or the files that started the app, and how they get to the app that is open already.
#include "../file.h"
#include "../link.h"
#include <windows.h>
#include <shellapi.h>
#include <stdlib.h>
#include <string.h>

bool oxy_window_argument(int which, char *out, size_t room) {
    int n = 0;
    LPWSTR *all = CommandLineToArgvW(GetCommandLineW(), &n);
    bool good = all && n > which && WideCharToMultiByte(CP_UTF8, 0, all[which], -1, out, (int)room, NULL, NULL) > 0;
    LocalFree(all);
    return good;
}

// `kind` is 1 for a file, see `thread.c`.
static void give(HWND mailbox, ULONG_PTR kind, const char *text) {
    COPYDATASTRUCT data = {.dwData = kind, .cbData = (DWORD)strlen(text) + 1, .lpData = (void *)text};
    SendMessageTimeoutW(mailbox, WM_COPYDATA, 0, (LPARAM)&data, SMTO_ABORTIFHUNG, 5000, NULL);
}

// `open` is a window of the other app.
void oxy_window_forward(HWND open) {
    DWORD wanted = 0, process = 0;
    HWND mailbox = NULL;
    GetWindowThreadProcessId(open, &wanted);
    do {
        mailbox = FindWindowExW(HWND_MESSAGE, mailbox, L"OxyMailbox", NULL);
        if (mailbox) GetWindowThreadProcessId(mailbox, &process);
    } while (mailbox && process != wanted);
    char link[4096];
    if (!mailbox) return;
    if (oxy_window_argument(1, link, sizeof link) && oxy_window_is_link(link)) give(mailbox, 0, link);
    bool more = oxy_window_has_files();
    for (int i = 1; more; i++) {
        char *path = oxy_window_file_argument(i, &more);
        if (path) give(mailbox, 1, path);
        free(path);
    }
}
