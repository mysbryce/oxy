// Tells `update` when the app's own window fills the screen, and when it no longer does.
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

static uint8_t *texts[2]; // the message for "no" and for "yes"
static size_t lengths[2];
static bool last;

static void keep(int which, const uint8_t *json, size_t len) {
    uint8_t *copy = malloc(len);
    if (!copy) return;
    memcpy(copy, json, len);
    free(texts[which]);
    texts[which] = copy, lengths[which] = len;
}

void oxy_window_take_maximize(const uint8_t *yes, size_t yes_len, const uint8_t *no, size_t no_len) { keep(1, yes, yes_len), keep(0, no, no_len); }

// `win/window.c` calls this, and on Linux the webview, because it needs GTK.
void oxy_window_maximized(bool now) {
    if (now == last) return;
    last = now;
    if (texts[now]) oxy_window_add_message(texts[now], lengths[now]);
}
