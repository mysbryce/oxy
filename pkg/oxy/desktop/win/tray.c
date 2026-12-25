// The icon in the tray, next to the clock. Windows sends its clicks to a window of its own, which nobody sees.
#include "menu.h"
#include <shellapi.h>
#include <windowsx.h>

enum { FROM_ICON = WM_APP };

static NOTIFYICONDATAW icon = {.cbSize = sizeof icon, .uID = 1};
static Menu *tray; // NULL when there is no icon
static UINT restarted; // what Windows sends when its taskbar starts again, without the icons it had

static bool show_window(void) {
    HWND window = oxy_desktop_hidden_window();
    if (!window) return false;
    ShowWindow(window, SW_SHOW);
    if (IsIconic(window)) ShowWindow(window, SW_RESTORE);
    return SetForegroundWindow(window), true;
}

// The mark says that the tray has the icon, for `close_to_tray` in `pkg/oxy/win/window.c`. Without the icon, a hidden window comes back.
static bool show_icon(void) {
    if (!Shell_NotifyIconW(NIM_ADD, &icon)) return RemovePropW(icon.hWnd, L"oxy-tray-icon"), show_window(), false;
    SetPropW(icon.hWnd, L"oxy-tray-icon", icon.hWnd);
    icon.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &icon);
    return true;
}

// Windows would keep the icon of an app that has ended until the mouse moves over it.
static void hide_icon(void) {
    if (tray) Shell_NotifyIconW(NIM_DELETE, &icon), RemovePropW(icon.hWnd, L"oxy-tray-icon");
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l) {
    static bool open;
    if (message == restarted && tray) show_icon();
    bool clicked = message == FROM_ICON && (LOWORD(l) == NIN_SELECT || LOWORD(l) == NIN_KEYSELECT || LOWORD(l) == WM_CONTEXTMENU);
    bool shown = clicked && LOWORD(l) != WM_CONTEXTMENU && show_window();
    if (clicked && !shown && tray && !open) {
        open = true;
        oxy_desktop_pop_up(window, tray, (POINT){GET_X_LPARAM(w), GET_Y_LPARAM(w)});
        open = false;
    }
    return DefWindowProcW(window, message, w, l);
}

static bool make_window(void) {
    WNDCLASSW class = {.lpfnWndProc = on_message, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"OxyTray"};
    RegisterClassW(&class);
    restarted = RegisterWindowMessageW(L"TaskbarCreated");
    icon.hWnd = CreateWindowExW(WS_EX_TOOLWINDOW, class.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, NULL, NULL, class.hInstance, NULL);
    ChangeWindowMessageFilterEx(icon.hWnd, restarted, MSGFLT_ALLOW, NULL); // Windows keeps it from an app that runs as administrator
    icon.uCallbackMessage = FROM_ICON;
    // The picture that `oxy build` has put into the program, or the one that Windows has for all programs.
    icon.hIcon = LoadImageW(class.hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED);
    if (!icon.hIcon) icon.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    if (icon.hWnd) atexit(hide_icon);
    return icon.hWnd;
}

// Returns 0, -1 when there is no tray now, or an error code. The icon still appears when the tray starts later.
int32_t oxy_desktop_set_tray(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len) {
    (void)id, (void)id_len;
    Menu *menu = oxy_desktop_take_menu();
    if (!icon.hWnd && menu && !make_window()) {
        int32_t code = (int32_t)GetLastError();
        oxy_desktop_free_menu(menu);
        return code;
    }
    bool had = tray;
    if (!menu) hide_icon(), show_window();
    oxy_desktop_free_menu(tray);
    tray = menu;
    if (!menu) return 0;
    wchar_t *name = oxy_desktop_to_wide(title, title_len);
    wcsncpy_s(icon.szTip, ARRAYSIZE(icon.szTip), name ? name : L"", _TRUNCATE);
    free(name);
    icon.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    return (had && Shell_NotifyIconW(NIM_MODIFY, &icon)) || show_icon() ? 0 : -1;
}
