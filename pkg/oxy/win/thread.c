// Messages for `update` from another thread, such as one that installs or downloads something. A hidden window carries
// them to the thread of the windows, because `message.c` is only for that one.
#include "../link.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

static HWND mailbox;

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM len, LPARAM json) {
    if (message == WM_COPYDATA) { // a link, from the same app that was started again
        const COPYDATASTRUCT *data = (const COPYDATASTRUCT *)json;
        if (!data->cbData || ((const char *)data->lpData)[data->cbData - 1]) return 0;
        oxy_window_add_link(data->lpData);
    } else if (message == WM_APP) {
        oxy_window_add_message((const uint8_t *)json, len);
        free((void *)json);
    } else return DefWindowProcW(window, message, len, json);
    PostMessageW(window, WM_NULL, 0, 0); // wakes `run`, which looks for the message after each event
    return 0;
}

// Its title is the name of the app's links, so that a second start can find it.
void oxy_window_listen(void) {
    wchar_t title[128] = L"";
    if (oxy_window_scheme()) MultiByteToWideChar(CP_UTF8, 0, oxy_window_scheme(), -1, title, ARRAYSIZE(title));
    if (mailbox) { SetWindowTextW(mailbox, title); return; }
    WNDCLASSW class = {.lpfnWndProc = on_message, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"OxyMailbox"};
    RegisterClassW(&class);
    mailbox = CreateWindowExW(0, class.lpszClassName, title, 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, class.hInstance, NULL);
}

// Any thread can call this, after `oxy_window_listen`.
void oxy_window_send(const char *json) {
    size_t len = strlen(json);
    char *copy = malloc(len + 1);
    if (!copy) return;
    memcpy(copy, json, len + 1);
    if (!PostMessageW(mailbox, WM_APP, len, (LPARAM)copy)) free(copy);
}
