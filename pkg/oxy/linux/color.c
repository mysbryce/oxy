// Light or dark: what the app asks for, or else what the desktop says through its portal:
// https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.Settings.html
// GLib is there in every webview app, and in a native app with `oxy.desktop`. Without it, nobody knows, and a native app is dark.
#include <stddef.h>
#include <stdint.h>

enum { SYSTEM, LIGHT, DARK }; // see `color.blood`. As an answer, 0 is "nobody knows"
static uint32_t asked, desktop;

#define MAYBE __attribute__((weak))
typedef void Any;
MAYBE Any *g_bus_get_sync(int type, Any *cancellable, Any **error);
MAYBE Any *g_dbus_connection_call_sync(Any *bus, const char *name, const char *path, const char *interface, const char *method, Any *arguments, const Any *type, int flags, int timeout, Any *cancellable, Any **error);
MAYBE unsigned g_dbus_connection_signal_subscribe(Any *bus, const char *sender, const char *interface, const char *member, const char *path, const char *argument, int flags, void (*on_signal)(Any *, const char *, const char *, const char *, const char *, Any *, Any *), Any *data, Any *free);
MAYBE Any *g_variant_new(const char *format, ...);
MAYBE void g_variant_get(Any *value, const char *format, ...);
MAYBE Any *g_variant_get_variant(Any *value);
MAYBE int g_variant_is_of_type(Any *value, const char *type);
MAYBE uint32_t g_variant_get_uint32(Any *value);
MAYBE void g_variant_unref(Any *value);

void oxy_window_wake(void);

// The portal says 1 for dark and 2 for light. 0 is "no preference", which is what GNOME says while its windows are light.
static void take(Any *value) {
    while (value && g_variant_is_of_type(value, "v")) {
        Any *inner = g_variant_get_variant(value);
        g_variant_unref(value);
        value = inner;
    }
    if (value && g_variant_is_of_type(value, "u")) desktop = g_variant_get_uint32(value) == 1 ? DARK : LIGHT;
    if (value) g_variant_unref(value);
}

static void on_change(Any *bus, const char *sender, const char *path, const char *interface, const char *member, Any *values, Any *data) {
    (void)bus, (void)sender, (void)path, (void)interface, (void)member, (void)data;
    const char *group = NULL, *key = NULL;
    Any *value = NULL;
    if (!g_variant_is_of_type(values, "(ssv)")) return;
    g_variant_get(values, "(&s&sv)", &group, &key, &value);
    if (!__builtin_strcmp(key, "color-scheme")) take(value), oxy_window_wake(); else g_variant_unref(value);
}

static void ask(void) {
    static const char *const name = "org.freedesktop.portal.Desktop", *const path = "/org/freedesktop/portal/desktop", *const settings = "org.freedesktop.portal.Settings", *const group = "org.freedesktop.appearance";
    Any *bus = g_bus_get_sync ? g_bus_get_sync(2, NULL, NULL) : NULL; // the person's own bus
    if (!bus) return;
    g_dbus_connection_signal_subscribe(bus, name, settings, "SettingChanged", path, group, 0, on_change, NULL, NULL);
    Any *answer = g_dbus_connection_call_sync(bus, name, path, settings, "Read", g_variant_new("(ss)", group, "color-scheme"), NULL, 0, 1000, NULL, NULL), *value = NULL;
    if (!answer) return;
    if (g_variant_is_of_type(answer, "(v)")) g_variant_get(answer, "(v)", &value), take(value);
    g_variant_unref(answer);
}

// 1 is light, 2 is dark, and 0 is "nobody knows".
uint32_t oxy_window_colors(void) {
    static int done;
    if (asked != SYSTEM) return asked;
    if (!done) done = 1, ask();
    return desktop;
}

void oxy_window_use_colors(uint32_t scheme) { asked = scheme; }
