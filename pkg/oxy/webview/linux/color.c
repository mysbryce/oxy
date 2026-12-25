// Light or dark pages. GTK's setting colors the title bar, and WebKitGTK gives it to the page as `prefers-color-scheme`.
#include "webview.h"

// In `oxy`: 1 is light, 2 is dark, and 0 is "nobody knows". Then GTK decides.
uint32_t oxy_window_colors(void);

// After each event, because the person can change the desktop's setting at any time.
void oxy_webview_follow_colors(void) {
    static uint32_t last;
    uint32_t now = oxy_window_colors();
    if (now == last) return;
    last = now;
    if (now) g_object_set(gtk_settings_get_default(), "gtk-application-prefer-dark-theme", now == 2, NULL);
}

void oxy_webview_use_colors(uint32_t scheme) { (void)scheme; }
