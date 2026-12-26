// What the buttons of a title bar do.
#include "desktop.h"

static BOOL CALLBACK first_visible(HWND window, LPARAM found) {
    if (!IsWindowVisible(window)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

typedef struct { const wchar_t *mark; HWND window; } Search;

static BOOL CALLBACK has_mark(HWND window, LPARAM l) {
    Search *search = (Search *)l;
    if (!GetPropW(window, search->mark)) return TRUE;
    search->window = window;
    return FALSE;
}

// The window that `win/window.c` in the package `oxy` has given this mark.
static HWND marked(const wchar_t *mark) {
    Search search = {mark, NULL};
    EnumThreadWindows(GetCurrentThreadId(), has_mark, (LPARAM)&search);
    return search.window;
}

// The app's window when closing it has only hidden it (`close_to_tray`), or NULL.
HWND oxy_desktop_hidden_window(void) { return marked(L"oxy-in-tray"); }

// The window that the app has opened first. The others close with it.
HWND oxy_desktop_own_window(void) { return marked(L"oxy-own"); }

// The app's window, whichever front end made it.
HWND oxy_desktop_window(void) {
    HWND window = GetActiveWindow();
    // The tray icon has a window too, which nobody sees.
    if (!window || !IsWindowVisible(window)) window = NULL, EnumThreadWindows(GetCurrentThreadId(), first_visible, (LPARAM)&window);
    return window ? window : oxy_desktop_hidden_window();
}

void oxy_desktop_minimize(void) {
    PostMessageW(oxy_desktop_window(), WM_SYSCOMMAND, SC_MINIMIZE, 0);
}

void oxy_desktop_toggle_maximize(void) {
    HWND window = oxy_desktop_window();
    if (!(GetWindowLongW(window, GWL_STYLE) & WS_MAXIMIZEBOX)) return; // `resizable: false`
    PostMessageW(window, WM_SYSCOMMAND, IsZoomed(window) ? SC_RESTORE : SC_MAXIMIZE, 0);
}

bool oxy_desktop_is_maximized(void) { return IsZoomed(oxy_desktop_window()); }

void oxy_desktop_close(void) {
    PostMessageW(oxy_desktop_window(), WM_CLOSE, 0, 0);
}
