// See `window.blood`. On Linux the webview does most of this itself, because it needs GTK.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static bool to_tray;
static float least_width, least_height;
static bool can_resize = true;

bool oxy_window_first(const uint8_t *id, size_t len) { return (void)id, (void)len, true; }
void oxy_window_place(const uint8_t *app, size_t app_len, const uint8_t *name, size_t name_len, float width, float height, bool show, bool remember, bool tray) {
    (void)app, (void)app_len, (void)name, (void)width, (void)height, (void)show, (void)remember;
    if (!name_len) to_tray = tray;
}
// Whether the app's own window has `close_to_tray`.
bool oxy_window_closes_to_tray(void) { return to_tray; }
void oxy_window_limit(float width, float height, bool resizable, bool on_top) { (void)on_top, least_width = width, least_height = height, can_resize = resizable; }
// For the next window. False when nobody can change its size.
bool oxy_window_limits(int *width, int *height) { return *width = (int)least_width, *height = (int)least_height, can_resize; }
void oxy_window_listen(void) {}

// GLib is there in every webview app. A native app looks ten times a second, see `oxy_native_share_turn`.
__attribute__((weak)) void g_main_context_wakeup(void *context);
void oxy_window_wake(void) { if (g_main_context_wakeup) g_main_context_wakeup(NULL); }
