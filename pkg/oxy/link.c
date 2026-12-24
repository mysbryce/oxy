// Links such as `my-app://open`, which the system gives to the app: as an argument when it starts it, or to the app that is
// open already. Each one becomes a message for `update`.
#include "link.h"
#include <stdlib.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

enum { LONGEST = 4096 };
static char *scheme, *before, *after; // the name before `:`, and the message around the link

static char *copy(const uint8_t *text, size_t len) {
    char *out = malloc(len + 1);
    if (out) memcpy(out, text, len), out[len] = 0;
    return out;
}

static char small(char c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }

const char *oxy_window_scheme(void) { return scheme; }

// Any program can send one, so it has to start with the app's own name, and has no control characters.
bool oxy_window_is_link(const char *text) {
    size_t n = scheme ? strlen(scheme) : 0, i = 0;
    if (!n) return false;
    for (; i < n; i++) if (small(text[i]) != scheme[i]) return false;
    if (text[n] != ':') return false;
    for (i = 0; text[i]; i++) if ((unsigned char)text[i] < 32 || i > LONGEST) return false;
    return true;
}

// Puts a text into a message, between the parts before and after it. The result has to be freed.
char *oxy_window_fill(const char *before, const char *text, const char *after) {
    char *json = malloc(strlen(before) + strlen(text) * 2 + strlen(after) + 1), *at = json;
    if (!json) return NULL;
    at = strcpy(json, before) + strlen(before);
    for (; *text; text++) {
        if (*text == '"' || *text == '\\') *at++ = '\\';
        *at++ = (unsigned char)*text < 32 ? ' ' : *text;
    }
    strcpy(at, after);
    return json;
}

void oxy_window_add_link(const char *text) {
    char *json = oxy_window_is_link(text) ? oxy_window_fill(before, text, after) : NULL;
    if (json) oxy_window_add_message((const uint8_t *)json, strlen(json));
    free(json);
}

void oxy_window_take_links(const uint8_t *name, size_t name_len, const uint8_t *first, size_t first_len, const uint8_t *last, size_t last_len) {
    if (scheme) return;
    scheme = copy(name, name_len), before = copy(first, first_len), after = copy(last, last_len);
    if (!scheme || !before || !after) { scheme = NULL; return; }
    for (char *c = scheme; *c; c++) *c = small(*c);
    oxy_window_listen();
    char link[LONGEST * 3];
    if (oxy_window_argument(link, sizeof link)) oxy_window_add_link(link);
}
