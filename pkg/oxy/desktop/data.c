// The settings and the log of an app: `settings.json` and `app.log` in its data folder.
#include "answer.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

static char *to_text(const uint8_t *text, size_t len) {
    char *out = calloc(len + 1, 1);
    if (out && len) memcpy(out, text, len);
    return out;
}

// The length of the settings, or -1 when there are none yet.
int64_t oxy_desktop_load(const uint8_t *id, size_t id_len) {
    char *app = to_text(id, id_len), *text = NULL;
    FILE *f = app ? oxy_desktop_open_data(app, "settings.json", "rb") : NULL;
    long size = f && !fseek(f, 0, SEEK_END) ? ftell(f) : -1;
    if (size >= 0 && !fseek(f, 0, SEEK_SET)) text = calloc((size_t)size + 1, 1);
    if (text && fread(text, 1, (size_t)size, f) != (size_t)size) free(text), text = NULL;
    if (f) fclose(f);
    free(app);
    return text ? oxy_desktop_keep(text) : -1;
}

// Returns 0, or 1 when the disk refuses. The old settings stay until the new ones are complete.
int32_t oxy_desktop_save(const uint8_t *id, size_t id_len, const uint8_t *json, size_t len) {
    char *app = to_text(id, id_len);
    FILE *f = app ? oxy_desktop_open_data(app, "settings.new", "wb") : NULL;
    bool good = f && fwrite(json, 1, len, f) == len;
    if (f && fclose(f)) good = false;
    good = good && oxy_desktop_replace_data(app, "settings.new", "settings.json");
    free(app);
    return good ? 0 : 1;
}

// Adds a line with the time. A log that passes one megabyte becomes `app.old.log`, and a new one starts.
void oxy_desktop_log(const uint8_t *id, size_t id_len, const uint8_t *text, size_t len) {
    char *app = to_text(id, id_len), when[32] = "";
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
