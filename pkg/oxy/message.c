// Messages for `update` that do not come from the window, such as a shortcut. `run` takes them one at a time.
// Only the window's own thread uses these.
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Message {
    struct Message *next;
    size_t len;
    char text[]; // JSON, not NUL-terminated
} Message;

static Message *first, *last;

void oxy_window_add_message(const uint8_t *json, size_t len) {
    Message *m = malloc(sizeof *m + len);
    if (!m) return;
    m->next = NULL, m->len = len;
    memcpy(m->text, json, len);
    if (first) last->next = m; else first = m;
    last = m;
}

bool oxy_window_has_message(void) { return first; }

// The length of the oldest message, or -1 when there is none.
int64_t oxy_window_next_message(void) { return first ? (int64_t)first->len : -1; }

// Moves the oldest message into `out`, which must have exactly that length.
void oxy_window_take_message(uint8_t *out, size_t len) {
    if (!first || first->len != len) return;
    Message *m = first;
    memcpy(out, m->text, len);
    first = m->next;
    free(m);
}
