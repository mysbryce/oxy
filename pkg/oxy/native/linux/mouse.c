// The right mouse button. `pkg/ui` reads its events with the functions of libxcb and libwayland below, and drops that button.
// So ours stand in front of them, only for the code in this program: they write the button down, and tell `ui` that the
// mouse has moved to where it is, which wakes the window.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <wayland-client.h>
#include <xcb/xcb.h>

#define OURS __attribute__((visibility("hidden")))
#define RIGHT 0x111 // BTN_RIGHT in linux/input-event-codes.h

// Each window has a connection of its own. `shell` is what `ui` keeps of a window on Wayland, and `number` is ours.
typedef struct Mouse {
    struct Mouse *before;
    void *connection, *shell;
    const struct wl_pointer_listener *next;
    wl_fixed_t x, y;
    uint64_t number;
    _Atomic bool clicked;
} Mouse;
static Mouse *mice, *newest;

// Of a closed window, the mouse stays here until another connection has the same address.
static void *new_mouse(void *connection) {
    Mouse *m = mice;
    while (m && m->connection != connection) m = m->before;
    if (!m) {
        m = calloc(1, sizeof *m);
        if (!m) return connection;
        m->before = mice, m->connection = connection, mice = m;
    }
    m->shell = NULL, m->number = UINT64_MAX, m->clicked = false;
    newest = m;
    return connection;
}

// The window that has just opened gets its number. Only one opens at a time.
void oxy_native_name_mouse(uint64_t number) {
    if (newest) newest->number = number;
}

// Whether somebody has clicked with the right button since the last question: -2, and then `ui` knows where, or -1.
int64_t oxy_native_right_click(uint64_t number) {
    for (Mouse *m = mice; m; m = m->before) {
        if (m->number == number && atomic_exchange(&m->clicked, false)) return -2;
    }
    return -1;
}

OURS xcb_connection_t *xcb_connect(const char *display, int *screen) {
    xcb_connection_t *(*real)(const char *, int *) = dlsym(RTLD_NEXT, "xcb_connect");
    return new_mouse(real(display, screen));
}

OURS xcb_generic_event_t *xcb_poll_for_event(xcb_connection_t *connection) {
    static xcb_generic_event_t *(*real)(xcb_connection_t *);
    if (!real) real = dlsym(RTLD_NEXT, "xcb_poll_for_event");
    xcb_generic_event_t *event = real(connection);
    if (!event || (event->response_type & 0x7f) != XCB_BUTTON_PRESS || ((xcb_button_press_event_t *)event)->detail != 3) return event;
    for (Mouse *m = mice; m; m = m->before) {
        if (m->connection == connection) m->clicked = true;
    }
    event->response_type = XCB_MOTION_NOTIFY; // which has the same fields
    ((xcb_motion_notify_event_t *)event)->detail = XCB_MOTION_NORMAL;
    return event;
}

OURS struct wl_display *wl_display_connect(const char *name) {
    struct wl_display *(*real)(const char *) = dlsym(RTLD_NEXT, "wl_display_connect");
    return new_mouse(real(name));
}

static Mouse *mouse_of(void *shell) {
    Mouse *m = mice;
    while (m && m->shell != shell) m = m->before;
    return m;
}
static void enter(void *shell, struct wl_pointer *p, uint32_t serial, struct wl_surface *surface, wl_fixed_t x, wl_fixed_t y) {
    Mouse *m = mouse_of(shell);
    m->x = x, m->y = y;
    m->next->enter(shell, p, serial, surface, x, y);
}
static void motion(void *shell, struct wl_pointer *p, uint32_t time, wl_fixed_t x, wl_fixed_t y) {
    Mouse *m = mouse_of(shell);
    m->x = x, m->y = y;
    m->next->motion(shell, p, time, x, y);
}
static void button(void *shell, struct wl_pointer *p, uint32_t serial, uint32_t time, uint32_t which, uint32_t state) {
    Mouse *m = mouse_of(shell);
    m->next->button(shell, p, serial, time, which, state);
    if (which != RIGHT || state != WL_POINTER_BUTTON_STATE_PRESSED) return;
    m->clicked = true;
    m->next->motion(shell, p, time, m->x, m->y);
}

OURS int wl_proxy_add_listener(struct wl_proxy *proxy, void (**functions)(void), void *data) {
    static int (*real)(struct wl_proxy *, void (**)(void), void *);
    if (!real) real = dlsym(RTLD_NEXT, "wl_proxy_add_listener");
    const char *kind = wl_proxy_get_class(proxy);
    if (!newest || !data || __builtin_strcmp(kind, "wl_pointer")) return real(proxy, functions, data);
    // Another mouse of a window that we know, or the first one of the newest window. An older window can have been at the same address.
    Mouse *m = newest->shell ? mouse_of(data) : newest;
    if (!m) return real(proxy, functions, data);
    Mouse *old = mouse_of(data);
    if (old) old->shell = NULL;
    static struct wl_pointer_listener ours; // The other functions stay those of `ui`, whose windows all have the same.
    ours = *(const struct wl_pointer_listener *)functions;
    m->shell = data, m->next = (const struct wl_pointer_listener *)functions;
    ours.enter = enter, ours.motion = motion, ours.button = button;
    return real(proxy, (void (**)(void))&ours, data);
}
