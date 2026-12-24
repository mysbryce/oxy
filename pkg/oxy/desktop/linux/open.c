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

// Returns -1 when nothing is there. A program does not run: it opens as a file, or not at all.
int32_t oxy_desktop_open_path(const uint8_t *path, size_t len) {
    char *text = g_strndup((const char *)path, len);
    GFile *file = g_file_new_for_path(text);
    char *address = g_file_get_uri(file);
    int32_t code = !*text || !g_file_query_exists(file, NULL) ? -1 : g_app_info_launch_default_for_uri(address, NULL, NULL) ? 0 : 1;
    g_free(address), g_object_unref(file), g_free(text);
    return code;
}
