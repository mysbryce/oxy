// Opens a link or a file in the program that the person chose for it.
#include <gio/gio.h>
#include <stdint.h>

// Blood has checked that this is a web or mail address. Returns 0, or 1 when no program can open it.
int32_t oxy_desktop_open_link(const uint8_t *link, size_t len) {
    char *target = g_strndup((const char *)link, len);
    int32_t code = g_app_info_launch_default_for_uri(target, NULL, NULL) ? 0 : 1;
    g_free(target);
    return code;
}

// The answer of the file manager. Without one, the folder opens.
static void shown(GObject *bus, GAsyncResult *result, gpointer folder) {
    g_autoptr(GVariant) answer = g_dbus_connection_call_finish(G_DBUS_CONNECTION(bus), result, NULL);
    if (!answer) g_app_info_launch_default_for_uri(folder, NULL, NULL);
    g_free(folder);
}

// Selects a file in the file manager, which every desktop starts by this name on D-Bus. Returns -1 when nothing is there.
// It does not wait, because the file manager can need seconds to start.
int32_t oxy_desktop_reveal(const uint8_t *path, size_t len) {
    g_autofree char *text = g_strndup((const char *)path, len);
    g_autoptr(GFile) file = g_file_new_for_path(text);
    if (!*text || !g_file_query_exists(file, NULL)) return -1;
    g_autoptr(GFile) parent = g_file_get_parent(file);
    g_autofree char *address = g_file_get_uri(file);
    char *folder = g_file_get_uri(parent ? parent : file);
    g_autoptr(GDBusConnection) bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (!bus) {
        int32_t code = g_app_info_launch_default_for_uri(folder, NULL, NULL) ? 0 : 1;
        return g_free(folder), code;
    }
    const char *addresses[] = {address, NULL};
    g_dbus_connection_call(bus, "org.freedesktop.FileManager1", "/org/freedesktop/FileManager1", "org.freedesktop.FileManager1", "ShowItems",
        g_variant_new("(^ass)", addresses, ""), NULL, G_DBUS_CALL_FLAGS_NONE, -1, NULL, shown, folder);
    return 0;
}

// Returns -1 when nothing is there. A program does not run: it opens as a file, or not at all.
int32_t oxy_desktop_open_path(const uint8_t *path, size_t len) {
    char *text = g_strndup((const char *)path, len);
    GFile *file = g_file_new_for_path(text);
    char *address = g_file_get_uri(file);
    int32_t code = !*text || !g_file_query_exists(file, NULL) ? -1 : g_app_info_launch_default_for_uri(address, NULL, NULL) ? 0 : 1;
    g_free(address), g_object_unref(file), g_free(text);
    return code;
}
