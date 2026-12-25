// A hidden window that wakes `run` when another thread has a message for `update`, such as one that installs or downloads
// something. It also gets the links and files that open the app.
#include "../file.h"
#include "../link.h"
#include <windows.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

static HWND mailbox;

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM len, LPARAM json) {
    if (message == WM_COPYDATA) { // a link or a file, from the same app that was started again
        const COPYDATASTRUCT *data = (const COPYDATASTRUCT *)json;
        if (!data->cbData || ((const char *)data->lpData)[data->cbData - 1]) return 0;
        if (data->dwData == 1) oxy_window_add_file(data->lpData); else oxy_window_add_link(data->lpData);
    } else return DefWindowProcW(window, message, len, json);
    return 0;
}

void oxy_window_listen(void) {
    if (mailbox) return;
    WNDCLASSW class = {.lpfnWndProc = on_message, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"OxyMailbox"};
    RegisterClassW(&class);
    mailbox = CreateWindowExW(0, class.lpszClassName, NULL, 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, class.hInstance, NULL);
}

// `run` looks for a message after each event, also after one that says nothing. Before the first window there is nobody to wake.
void oxy_window_wake(void) { if (mailbox) PostMessageW(mailbox, WM_NULL, 0, 0); }

void oxy_window_send(const char *json) { oxy_window_add_message((const uint8_t *)json, strlen(json)); }
