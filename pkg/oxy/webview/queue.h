// What the C code of every system shares: the results of `oxy_webview_open`, and the calls that wait for Blood.
#pragma once
#include <stddef.h>
#include <stdint.h>

// Keep these in step with `open` in `webview.blood`.
enum { OXY_OK = 0, OXY_NO_RUNTIME = 1, OXY_NO_PAGE = 2, OXY_UNSAFE_PAGE = 3, OXY_FAILED = 4 };

typedef struct Call {
    struct Call *next;
    void *from; // the `Window` whose page called
    size_t len;
    char text[]; // UTF-8, not NUL-terminated
} Call;

// The oldest call, or NULL. Every C name in an app shares one list, so these names start with `oxy_webview_`.
extern Call *oxy_webview_first_call;

// In `../message.c`: whether a message from `oxy.send` waits. `oxy_webview_next` then returns -2.
bool oxy_window_has_message(void);
// The same for what is not for `update`, such as a window to open. `oxy_webview_next` then returns -3.
bool oxy_window_has_change(void);
void oxy_window_add_message(const uint8_t *json, size_t len);

// Adds a call with room for `len` bytes and returns that room, or NULL when there is no memory.
char *oxy_webview_add_call(void *from, size_t len);
// The `Window` of the call that Blood works on, or NULL. `oxy_webview_reply` answers it, and its views open there.
extern void *oxy_webview_caller;
void oxy_webview_drop_calls(void);
