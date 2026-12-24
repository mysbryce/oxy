// Menus: the bar of a window, the one at the mouse, and the one of the tray icon. Blood adds the entries one by one, and
// then says where the menu goes.
#pragma once
#include <stddef.h>
#include <stdint.h>

// Keep these in step with `menu.blood`. The entries after a submenu are inside it, until its end.
enum { OXY_ITEM = 0, OXY_SEPARATOR = 1, OXY_SUBMENU = 2, OXY_END = 3 };
enum { OXY_CAN_CHECK = 1, OXY_CHECKED = 2, OXY_DISABLED = 4 };

typedef struct Entry {
    uint32_t kind, flags;
    char *text, *message; // the message is JSON
} Entry;

typedef struct Menu {
    size_t count, room;
    Entry *entries;
} Menu;

// In `menu.c`, for every system.
Menu *oxy_desktop_take_menu(void); // what Blood has added, or NULL when that is nothing. Free it with `oxy_desktop_free_menu`
void oxy_desktop_free_menu(Menu *menu);
void oxy_desktop_choose_entry(const Menu *menu, size_t index); // sends its message to `update`
char *oxy_desktop_double(const char *text, char sign); // a copy that has `sign` twice, where one would underline a letter
