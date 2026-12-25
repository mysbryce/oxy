// The app's data folder: `~/.local/share/<id>`, or what XDG_DATA_HOME says. Under `oxy test`, it is in
// the folder that OXY_TEST names, and each test has its own, so that tests never change what the installed app has saved.
#include "../data.h"
#include <errno.h>
#include <glib/gstdio.h>
#include <unistd.h>

static char *folder_of(const char *id) {
    static char own[64]; // the process, and when it first asked, because a later process can have the same number
    const char *test = g_getenv("OXY_TEST");
    if (!test) return g_build_filename(g_get_user_data_dir(), id, NULL);
    if (!*own) g_snprintf(own, sizeof own, "%d-%" G_GINT64_FORMAT, getpid(), g_get_monotonic_time());
    return g_build_filename(test, own, id, NULL);
}

FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode) {
    char *folder = folder_of(id), *path = g_build_filename(folder, name, NULL);
    if (*mode != 'r') g_mkdir_with_parents(folder, 0700);
    FILE *f = g_fopen(path, mode);
    g_free(folder), g_free(path);
    return f;
}

bool oxy_desktop_has_data(const char *id, const char *name) {
    char *folder = folder_of(id), *path = g_build_filename(folder, name, NULL);
    bool there = g_file_test(path, G_FILE_TEST_EXISTS);
    g_free(folder), g_free(path);
    return there;
}

int32_t oxy_desktop_delete_data(const char *id, const char *name) {
    char *folder = folder_of(id), *path = g_build_filename(folder, name, NULL);
    int code = g_remove(path) && errno != ENOENT ? errno : 0;
    g_free(folder), g_free(path);
    return code;
}

bool oxy_desktop_replace_data(const char *id, const char *from, const char *to) {
    char *folder = folder_of(id), *old = g_build_filename(folder, from, NULL), *new = g_build_filename(folder, to, NULL);
    bool good = g_rename(old, new) == 0;
    g_free(folder), g_free(old), g_free(new);
    return good;
}
