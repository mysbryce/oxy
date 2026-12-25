// The files that somebody drops on a window or opens with the app. Each one becomes a message for `update`.
#include "file.h"
#include "link.h"
#include <stdlib.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

static char *name, *before, *after; // of the message, and what is around the path

static char *copy(const uint8_t *text, size_t len) {
    char *out = malloc(len + 1);
    if (out) memcpy(out, text, len), out[len] = 0;
    return out;
}

bool oxy_window_has_files(void) { return after; }

// A page may not send the message of a file, because then it could name any file.
bool oxy_window_is_file_message(const uint8_t *text, size_t len) { return after && strlen(name) == len && !memcmp(name, text, len); }

void oxy_window_add_file(const char *path) {
    char *json = after && path && *path ? oxy_window_fill(before, path, after) : NULL;
    if (json) oxy_window_add_message((const uint8_t *)json, strlen(json));
    free(json);
}

void oxy_window_take_files(const uint8_t *text, size_t len, const uint8_t *first, size_t first_len, const uint8_t *last, size_t last_len) {
    if (after) return;
    name = copy(text, len), before = copy(first, first_len);
    if (!name || !before || !(after = copy(last, last_len))) return;
    oxy_window_listen();
    bool more = true;
    for (int i = 1; more; i++) {
        char *path = oxy_window_file_argument(i, &more);
        oxy_window_add_file(path);
        free(path);
    }
}
