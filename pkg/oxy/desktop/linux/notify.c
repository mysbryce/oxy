// Notifications. Every desktop has a service for them: https://specifications.freedesktop.org/notification-spec
#include <gio/gio.h>
#include <stdint.h>

// Returns 0, or 1 when the desktop does not answer.
int32_t oxy_desktop_show(const uint8_t *id, size_t id_len, const uint8_t *app, size_t app_len, const uint8_t *title, size_t title_len, const uint8_t *body, size_t body_len) {
    char *texts[] = {g_strndup((const char *)id, id_len), g_strndup((const char *)app, app_len), g_strndup((const char *)title, title_len), g_markup_escape_text((const char *)body, (gssize)body_len)};
    GVariantBuilder hints;
    g_variant_builder_init(&hints, G_VARIANT_TYPE_VARDICT);
    g_variant_builder_add(&hints, "{sv}", "desktop-entry", g_variant_new_string(texts[0]));
    GVariant *message = g_variant_ref_sink(g_variant_new("(susssasa{sv}i)", texts[1], 0u, "", texts[2], texts[3], NULL, &hints, -1));
    GDBusConnection *bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    GVariant *answer = bus ? g_dbus_connection_call_sync(bus, "org.freedesktop.Notifications", "/org/freedesktop/Notifications", "org.freedesktop.Notifications", "Notify", message, NULL, G_DBUS_CALL_FLAGS_NONE, 2000, NULL, NULL) : NULL;
    int32_t result = answer ? 0 : 1;
    if (answer) g_variant_unref(answer);
    if (bus) g_object_unref(bus);
    g_variant_unref(message);
    for (size_t i = 0; i < G_N_ELEMENTS(texts); i++) g_free(texts[i]);
    return result;
}
