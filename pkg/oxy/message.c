// What waits for `run`, which takes it one at a time: messages for `update` that do not come from the window, such as a
// shortcut, and windows to open or close. Only the thread of the windows uses these.
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Message {
    struct Message *next;
    size_t len;
    char text[]; // JSON, not NUL-terminated
} Message;

// Keep these in step with `message.blood`.
enum { MESSAGES, WINDOWS, KINDS };
static struct { Message *first, *last; } waiting[KINDS];

void oxy_window_add(uint32_t kind, const uint8_t *json, size_t len) {
    Message *m = kind < KINDS ? malloc(sizeof *m + len) : NULL;
    if (!m) return;
    m->next = NULL, m->len = len;
    memcpy(m->text, json, len);
    if (waiting[kind].first) waiting[kind].last->next = m; else waiting[kind].first = m;
    waiting[kind].last = m;
}

// For C code that sends a message to `update`.
void oxy_window_add_message(const uint8_t *json, size_t len) { oxy_window_add(MESSAGES, json, len); }

bool oxy_window_has_message(void) { return waiting[MESSAGES].first; }

// The length of the oldest one, or -1 when there is none.
int64_t oxy_window_next(uint32_t kind) { return kind < KINDS && waiting[kind].first ? (int64_t)waiting[kind].first->len : -1; }

// Moves the oldest one into `out`, which must have exactly that length.
void oxy_window_take(uint32_t kind, uint8_t *out, size_t len) {
    Message *m = kind < KINDS ? waiting[kind].first : NULL;
    if (!m || m->len != len) return;
    memcpy(out, m->text, len);
    waiting[kind].first = m->next;
    free(m);
}
