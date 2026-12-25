// A hidden window that wakes `run` when another thread has a message for `update`, such as one that installs or downloads
// something. It also gets the links that open the app.
#include "../link.h"
#include <windows.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

static HWND mailbox;

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM len, LPARAM json) {
    if (message == WM_COPYDATA) { // a link, from the same app that was started again
        const COPYDATASTRUCT *data = (const COPYDATASTRUCT *)json;
        if (!data->cbData || ((const char *)data->lpData)[data->cbData - 1]) return 0;
        oxy_window_add_link(data->lpData);
    } else return DefWindowProcW(window, message, len, json);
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

// `run` looks for a message after each event, also after one that says nothing. Before the first window there is nobody to wake.
void oxy_window_wake(void) { if (mailbox) PostMessageW(mailbox, WM_NULL, 0, 0); }

void oxy_window_send(const char *json) { oxy_window_add_message((const uint8_t *)json, strlen(json)); }
