// Progress and a number on the app's icon in the dock. Ubuntu, KDE and others listen to this signal, and find the icon by
// the name of the app's `.desktop` file: https://wiki.ubuntu.com/Unity/LauncherAPI
#include <gio/gio.h>
#include <stdint.h>

static uint32_t state, number;
static double part;

static void show(const uint8_t *id, size_t id_len) {
    GDBusConnection *bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (!bus) return;
    char *app = g_strdup_printf("application://%.*s.desktop", (int)id_len, (const char *)id);
    GVariantBuilder values;
    g_variant_builder_init(&values, G_VARIANT_TYPE_VARDICT);
    g_variant_builder_add(&values, "{sv}", "count", g_variant_new_int64(number));
    g_variant_builder_add(&values, "{sv}", "count-visible", g_variant_new_boolean(number > 0));
    g_variant_builder_add(&values, "{sv}", "progress", g_variant_new_double(part));
    g_variant_builder_add(&values, "{sv}", "progress-visible", g_variant_new_boolean(state > 0));
    g_variant_builder_add(&values, "{sv}", "urgent", g_variant_new_boolean(state == 3));
    g_dbus_connection_emit_signal(bus, NULL, "/org/bloodpkgs/oxy/launcher", "com.canonical.Unity.LauncherEntry", "Update", g_variant_new("(sa{sv})", app, &values), NULL);
    g_dbus_connection_flush_sync(bus, NULL, NULL);
    g_free(app), g_object_unref(bus);
}

void oxy_desktop_set_progress(const uint8_t *id, size_t id_len, uint32_t kind, double how_far) {
    state = kind, part = how_far;
    show(id, id_len);
}

void oxy_desktop_set_badge(const uint8_t *id, size_t id_len, uint32_t count) {
    number = count;
    show(id, id_len);
}
