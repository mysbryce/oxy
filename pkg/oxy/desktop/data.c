// The settings and the log of an app: `settings.json` and `app.log` in its data folder.
#include "answer.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <process.h>
#define getpid _getpid
#else
#include <unistd.h>
#endif

char *oxy_desktop_to_text(const uint8_t *text, size_t len) {
    char *out = calloc(len + 1, 1);
    if (out && len) memcpy(out, text, len);
    return out;
}

char *oxy_desktop_read_data(const char *id, const char *name, size_t *len) {
    char *data = NULL;
    FILE *f = oxy_desktop_open_data(id, name, "rb");
    long size = f && !fseek(f, 0, SEEK_END) ? ftell(f) : -1;
    if (size >= 0 && !fseek(f, 0, SEEK_SET)) data = calloc((size_t)size + 1, 1);
    if (data && fread(data, 1, (size_t)size, f) != (size_t)size) free(data), data = NULL;
    if (f) fclose(f);
    *len = data ? (size_t)size : 0;
    return data;
}

bool oxy_desktop_write_data(const char *id, const char *name, const void *data, size_t len) {
    // An app can be open twice, so each process has a name of its own for the file that is not complete yet.
    char draft[32];
    snprintf(draft, sizeof draft, "data-%d.new", (int)getpid());
    FILE *f = oxy_desktop_open_data(id, draft, "wb");
    bool good = f && fwrite(data, 1, len, f) == len;
    if (f && fclose(f)) good = false;
    good = good && oxy_desktop_replace_data(id, draft, name);
    if (!good && f) oxy_desktop_delete_data(id, draft);
    return good;
}

// The length of the settings, or -1 when there are none yet.
int64_t oxy_desktop_load(const uint8_t *id, size_t id_len) {
    size_t len = 0;
    char *app = oxy_desktop_to_text(id, id_len), *text = app ? oxy_desktop_read_data(app, "settings.json", &len) : NULL;
    free(app);
    return text ? oxy_desktop_keep(text) : -1;
}

// Keeps a file that nobody can read under another name, so that the next `oxy_desktop_save` does not delete what is in it.
void oxy_desktop_put_aside(const uint8_t *id, size_t id_len) {
    char *app = oxy_desktop_to_text(id, id_len);
    if (app) oxy_desktop_replace_data(app, "settings.json", "settings.unreadable.json");
    free(app);
}

// Returns 0, or 1 when the disk refuses.
int32_t oxy_desktop_save(const uint8_t *id, size_t id_len, const uint8_t *json, size_t len) {
    char *app = oxy_desktop_to_text(id, id_len);
    bool good = app && oxy_desktop_write_data(app, "settings.json", json, len);
    free(app);
    return good ? 0 : 1;
}

// Adds a line with the time. A log that passes one megabyte becomes `app.old.log`, and a new one starts.
void oxy_desktop_log(const uint8_t *id, size_t id_len, const uint8_t *text, size_t len) {
    char *app = oxy_desktop_to_text(id, id_len), when[32] = "";
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local) strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S", local);
    if (getenv("OXY_DEV")) fprintf(stderr, "%s %.*s\n", when, (int)len, (const char *)text);
    FILE *f = app ? oxy_desktop_open_data(app, "app.log", "ab") : NULL;
    if (f && !fseek(f, 0, SEEK_END) && ftell(f) > 1000000) {
        fclose(f);
        oxy_desktop_replace_data(app, "app.log", "app.old.log");
        f = oxy_desktop_open_data(app, "app.log", "ab");
    }
    if (f) fprintf(f, "%s %.*s\n", when, (int)len, (const char *)text), fclose(f);
    free(app);
}
