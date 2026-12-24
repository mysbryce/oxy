// Shortcuts on Linux, with X11. Wayland gives an app no way to have them without asking the desktop, which few offer.
#include "../shortcut.h"
#include <glib-unix.h>
#include <stdlib.h>
#include <xcb/xcb.h>

static xcb_connection_t *x; // of its own, so that nothing here depends on GTK
static xcb_window_t root;

// The same keys arrive with other bits when Caps Lock or Num Lock is on.
static const uint16_t LOCKS[] = {0, XCB_MOD_MASK_LOCK, XCB_MOD_MASK_2, XCB_MOD_MASK_LOCK | XCB_MOD_MASK_2};

static uint16_t x_modifiers(uint32_t modifiers) {
    return (uint16_t)((modifiers & OXY_SHIFT ? XCB_MOD_MASK_SHIFT : 0) | (modifiers & OXY_CTRL ? XCB_MOD_MASK_CONTROL : 0) | (modifiers & OXY_ALT ? XCB_MOD_MASK_1 : 0) | (modifiers & OXY_SUPER ? XCB_MOD_MASK_4 : 0));
}

// The key on this keyboard that writes `sign`, or 0.
static xcb_keycode_t find_key(uint32_t sign) {
    const xcb_setup_t *setup = xcb_get_setup(x);
    uint8_t count = (uint8_t)(setup->max_keycode - setup->min_keycode + 1);
    xcb_get_keyboard_mapping_reply_t *map = xcb_get_keyboard_mapping_reply(x, xcb_get_keyboard_mapping(x, setup->min_keycode, count), NULL);
    xcb_keycode_t found = 0;
    for (int i = 0; map && !found && i < count; i++) {
        if (xcb_get_keyboard_mapping_keysyms(map)[i * map->keysyms_per_keycode] == sign) found = (xcb_keycode_t)(setup->min_keycode + i);
    }
    free(map);
    return found;
}

static gboolean on_input(int fd, GIOCondition condition, gpointer unused) {
    (void)fd, (void)condition, (void)unused;
    static xcb_timestamp_t released;
    xcb_generic_event_t *event;
    while ((event = xcb_poll_for_event(x))) {
        const xcb_key_press_event_t *press = (const xcb_key_press_event_t *)event; // a release has the same fields
        uint8_t kind = event->response_type & 0x7f;
        if (kind == XCB_KEY_RELEASE) released = press->time;
        // While the keys stay down, X11 repeats them as a release and a press at the same moment.
        if (kind == XCB_KEY_PRESS && press->time != released) {
            uint16_t held = press->state & (XCB_MOD_MASK_SHIFT | XCB_MOD_MASK_CONTROL | XCB_MOD_MASK_1 | XCB_MOD_MASK_4);
            for (Shortcut *s = oxy_desktop_shortcuts; s; s = s->next) {
                if (x_modifiers(s->modifiers) == held && find_key(s->key) == press->detail) oxy_desktop_press(s);
            }
        }
        free(event);
    }
    return xcb_connection_has_error(x) ? G_SOURCE_REMOVE : G_SOURCE_CONTINUE;
}

static bool connect_once(void) {
    if (x) return true;
    if (g_getenv("WAYLAND_DISPLAY") || !g_getenv("DISPLAY")) return false;
    int screen = 0;
    x = xcb_connect(NULL, &screen);
    if (xcb_connection_has_error(x)) return xcb_disconnect(x), x = NULL, false;
    xcb_screen_iterator_t screens = xcb_setup_roots_iterator(xcb_get_setup(x));
    while (screen-- > 0) xcb_screen_next(&screens);
    root = screens.data->root;
    g_unix_fd_add(xcb_get_file_descriptor(x), G_IO_IN | G_IO_HUP | G_IO_ERR, on_input, NULL);
    return true;
}

static void let_go(xcb_keycode_t key, uint32_t modifiers) {
    for (size_t i = 0; i < G_N_ELEMENTS(LOCKS); i++) xcb_ungrab_key(x, key, root, x_modifiers(modifiers) | LOCKS[i]);
    xcb_flush(x);
}

void oxy_desktop_remove_shortcut(uint32_t modifiers, uint32_t key, uint32_t x_key) {
    (void)key;
    Shortcut *s = oxy_desktop_find_shortcut(modifiers, x_key);
    if (!s) return;
    let_go(find_key(x_key), modifiers);
    oxy_desktop_drop_shortcut(s);
}

// Returns 0, -1 when another program has these keys, or 1 without X11 or without this key.
int32_t oxy_desktop_add_shortcut(uint32_t modifiers, uint32_t key, uint32_t x_key, const uint8_t *message, size_t len) {
    if (!connect_once()) return 1;
    oxy_desktop_remove_shortcut(modifiers, key, x_key);
    xcb_keycode_t code = find_key(x_key);
    if (!code) return 1;
    for (size_t i = 0; i < G_N_ELEMENTS(LOCKS); i++) {
        xcb_generic_error_t *error = xcb_request_check(x, xcb_grab_key_checked(x, true, root, x_modifiers(modifiers) | LOCKS[i], code, XCB_GRAB_MODE_ASYNC, XCB_GRAB_MODE_ASYNC));
        if (error) return free(error), let_go(code, modifiers), -1;
    }
    return oxy_desktop_keep_shortcut(modifiers, x_key, message, len) ? 0 : 1;
}
