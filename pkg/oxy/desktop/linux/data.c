// The app's data folder: `~/.local/share/<id>`, or what XDG_DATA_HOME says.
#include "../data.h"
#include <glib/gstdio.h>

FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode) {
    char *folder = g_build_filename(g_get_user_data_dir(), id, NULL), *path = g_build_filename(folder, name, NULL);
    if (*mode != 'r') g_mkdir_with_parents(folder, 0700);
    FILE *f = g_fopen(path, mode);
    g_free(folder), g_free(path);
    return f;
}

bool oxy_desktop_replace_data(const char *id, const char *from, const char *to) {
    char *old = g_build_filename(g_get_user_data_dir(), id, from, NULL), *new = g_build_filename(g_get_user_data_dir(), id, to, NULL);
    bool good = g_rename(old, new) == 0;
    g_free(old), g_free(new);
    return good;
}
