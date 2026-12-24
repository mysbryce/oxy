// What the buttons of a title bar do.
#include "desktop.h"

static BOOL CALLBACK first_visible(HWND window, LPARAM found) {
    if (!IsWindowVisible(window)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

static BOOL CALLBACK in_tray(HWND window, LPARAM found) {
    if (!GetPropW(window, L"oxy-in-tray")) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

// The app's window when closing it has only hidden it (`close_to_tray`), or NULL.
HWND oxy_desktop_hidden_window(void) {
    HWND window = NULL;
    EnumThreadWindows(GetCurrentThreadId(), in_tray, (LPARAM)&window);
    return window;
}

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
    PostMessageW(window, WM_SYSCOMMAND, IsZoomed(window) ? SC_RESTORE : SC_MAXIMIZE, 0);
}

void oxy_desktop_close(void) {
    PostMessageW(oxy_desktop_window(), WM_CLOSE, 0, 0);
}
