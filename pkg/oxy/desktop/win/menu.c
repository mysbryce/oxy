// The menu bar of a window, and menus at the mouse.
#include "menu.h"
#include <commctrl.h>

static HWND window_with_bar;
static Menu *bar;

// The number of an entry in Windows is its index plus 1, because 0 means that nobody chose one.
static void add_entries(HMENU to, const Menu *menu, size_t *at) {
    while (*at < menu->count) {
        size_t index = (*at)++;
        const Entry *e = &menu->entries[index];
        if (e->kind == OXY_END) return;
        if (e->kind == OXY_SEPARATOR) {
            AppendMenuW(to, MF_SEPARATOR, 0, NULL);
            continue;
        }
        char *name = oxy_desktop_double(e->text, '&');
        wchar_t *text = name ? oxy_desktop_to_wide((const uint8_t *)name, strlen(name)) : NULL;
        UINT flags = MF_STRING | (e->flags & OXY_CHECKED ? MF_CHECKED : 0) | (e->flags & OXY_DISABLED ? MF_GRAYED : 0);
        if (e->kind == OXY_SUBMENU) {
            HMENU inside = CreatePopupMenu();
            add_entries(inside, menu, at);
            if (!AppendMenuW(to, flags | MF_POPUP, (UINT_PTR)inside, text)) DestroyMenu(inside);
        } else {
            AppendMenuW(to, flags, index + 1, text);
        }
        free(name), free(text);
    }
}

void oxy_desktop_pop_up(HWND owner, const Menu *menu, POINT at) {
    HMENU shown = CreatePopupMenu();
    size_t start = 0;
    add_entries(shown, menu, &start);
    SetForegroundWindow(owner); // otherwise a click next to the menu does not close it
    UINT side = GetSystemMetrics(SM_MENUDROPALIGNMENT) ? TPM_RIGHTALIGN : TPM_LEFTALIGN;
    int chosen = TrackPopupMenuEx(shown, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON | side, at.x, at.y, owner, NULL);
    DestroyMenu(shown);
    if (chosen > 0) oxy_desktop_choose_entry(menu, (size_t)chosen - 1);
    PostMessageW(owner, WM_NULL, 0, 0); // wakes `run`, which looks for the message after each event
}

// Returns 0, or -1 without a window.
int32_t oxy_desktop_show_menu(void) {
    Menu *menu = oxy_desktop_take_menu();
    HWND window = oxy_desktop_window();
    RECT inside;
    POINT mouse;
    bool good = window && GetClientRect(window, &inside) && GetCursorPos(&mouse);
    if (good && menu) {
        // A key can open the menu while the mouse is somewhere else. Then it opens at the nearest place in the window.
        MapWindowPoints(window, NULL, (POINT *)&inside, 2);
        mouse.x = max(inside.left, min(mouse.x, inside.right - 1)), mouse.y = max(inside.top, min(mouse.y, inside.bottom - 1));
        oxy_desktop_pop_up(window, menu, mouse);
    }
    oxy_desktop_free_menu(menu);
    return good ? 0 : -1;
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    (void)data;
    if (message == WM_COMMAND && !l && HIWORD(w) == 0 && LOWORD(w)) {
        oxy_desktop_choose_entry(bar, LOWORD(w) - 1u);
        PostMessageW(window, WM_NULL, 0, 0);
        return 0;
    }
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, on_message, id), window_with_bar = NULL;
    return DefSubclassProc(window, message, w, l);
}

// Returns 0, -1 when there is no window with a title bar from Windows, or an error code.
int32_t oxy_desktop_set_menu(void) {
    Menu *menu = oxy_desktop_take_menu();
    // The first call comes from the app's own window. A later one can come from another window, and still means this one.
    HWND window = window_with_bar ? window_with_bar : oxy_desktop_window();
    HMENU old = window ? GetMenu(window) : NULL, new = menu ? CreateMenu() : NULL;
    size_t start = 0;
    if (menu) add_entries(new, menu, &start);
    int32_t code = !window ? -1 : !SetMenu(window, new) ? (int32_t)GetLastError() : 0;
    if (!code && new && !IsIconic(window)) {
        // Without the title bar, the app's own content covers the place of the menu.
        MENUBARINFO place = {.cbSize = sizeof place};
        POINT top = {0};
        ClientToScreen(window, &top);
        if (GetMenuBarInfo(window, OBJID_MENU, 0, &place) && top.y < place.rcBar.bottom) SetMenu(window, old), code = -1;
    }
    if (code) {
        if (new) DestroyMenu(new);
        oxy_desktop_free_menu(menu);
        return code;
    }
    if (old) DestroyMenu(old);
    oxy_desktop_free_menu(bar);
    bar = menu;
    if (!window_with_bar) SetWindowSubclass(window_with_bar = window, on_message, 2, 0);
    return 0;
}
