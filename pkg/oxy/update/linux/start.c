// Opens the new version, once this one has ended.
#include <glib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

// The `.deb` installs an app into `/usr/lib/<name>`. After an update, Linux calls the old program ` (deleted)`.
bool oxy_update_is_installed(const uint8_t *name, size_t len) {
    char own[4096];
    ssize_t n = readlink("/proc/self/exe", own, sizeof own - 1);
    own[n > 0 ? n : 0] = 0;
    g_autofree char *want = g_strdup_printf("/usr/lib/%.*s/%.*s", (int)len, name, (int)len, name);
    return !strcmp(own, want);
}

static void leave(void *unused) { (void)unused, setsid(); }

bool oxy_update_start(const uint8_t *name, size_t len) {
    g_autofree char *program = g_strdup_printf("/usr/lib/%.*s/%.*s", (int)len, name, (int)len, name);
    char old[16];
    g_snprintf(old, sizeof old, "%d", (int)getpid());
    char *line[] = {"/bin/sh", "-c", "while kill -0 \"$1\" 2>/dev/null; do sleep 0.2; done; exec \"$2\"", "sh", old, program, NULL};
    return g_spawn_async("/", line, NULL, G_SPAWN_DEFAULT, leave, NULL, NULL, NULL);
}
