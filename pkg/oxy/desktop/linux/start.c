// Starting with the computer: a file that every desktop reads after the person signs in.
// https://specifications.freedesktop.org/autostart-spec
#include <glib/gstdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

static char *path_of(const uint8_t *id, size_t len) {
    char *name = g_strdup_printf("%.*s.desktop", (int)len, (const char *)id), *path = g_build_filename(g_get_user_config_dir(), "autostart", name, NULL);
    g_free(name);
    return path;
}

// The program in quotes. The format gives these characters a meaning of their own.
static char *command_of(const char *program) {
    GString *out = g_string_new("\"");
    for (; *program; program++) {
        if (strchr("\"`$\\", *program)) g_string_append_c(out, '\\');
        if (*program == '%') g_string_append_c(out, '%');
        g_string_append_c(out, *program);
    }
    g_string_append_c(out, '"');
    return g_string_free(out, false);
}

// Returns 0, or 1 when the disk refuses.
int32_t oxy_desktop_start_with_computer(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, bool on) {
    char *path = path_of(id, id_len);
    int32_t code = 0;
    if (on) {
        char *program = g_file_read_link("/proc/self/exe", NULL), *folder = g_path_get_dirname(path), *name = g_strndup((const char *)title, title_len);
        char *command = program ? command_of(program) : NULL;
        GKeyFile *entry = g_key_file_new();
        g_key_file_set_string(entry, "Desktop Entry", "Type", "Application");
        g_key_file_set_string(entry, "Desktop Entry", "Name", name);
        if (command) g_key_file_set_string(entry, "Desktop Entry", "Exec", command);
        g_mkdir_with_parents(folder, 0700);
        if (!command || !g_key_file_save_to_file(entry, path, NULL)) code = 1;
        g_key_file_free(entry), g_free(program), g_free(folder), g_free(name), g_free(command);
    } else if (g_unlink(path) && g_file_test(path, G_FILE_TEST_EXISTS)) {
        code = 1;
    }
    g_free(path);
    return code;
}

bool oxy_desktop_starts_with_computer(const uint8_t *id, size_t id_len) {
    char *path = path_of(id, id_len);
    bool found = g_file_test(path, G_FILE_TEST_IS_REGULAR);
    g_free(path);
    return found;
}
