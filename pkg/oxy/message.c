// What waits for `run`, which takes it one at a time: messages for `update` that do not come from the window, such as a
// shortcut, and windows to open or close. Any thread can add one, and only the thread of the windows takes them.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
static SRWLOCK guard = SRWLOCK_INIT;
static void lock(void) { AcquireSRWLockExclusive(&guard); }
static void unlock(void) { ReleaseSRWLockExclusive(&guard); }
#else
#include <pthread.h>
static pthread_mutex_t guard = PTHREAD_MUTEX_INITIALIZER;
static void lock(void) { pthread_mutex_lock(&guard); }
static void unlock(void) { pthread_mutex_unlock(&guard); }
#endif

void oxy_window_wake(void); // `run` waits for an event of the window, so it has to hear about this too

typedef struct Message {
    struct Message *next;
    size_t len;
    char text[]; // JSON, not NUL-terminated
} Message;

// Keep these in step with `message.blood` and `edit.blood`.
enum { MESSAGES, WINDOWS, EDITS, KINDS };
static struct { Message *first, *last; } waiting[KINDS];

void oxy_window_add(uint32_t kind, const uint8_t *json, size_t len) {
    Message *m = kind < KINDS ? malloc(sizeof *m + len) : NULL;
    if (!m) return;
    m->next = NULL, m->len = len;
    memcpy(m->text, json, len);
    lock();
    if (waiting[kind].first) waiting[kind].last->next = m; else waiting[kind].first = m;
    waiting[kind].last = m;
    unlock();
    oxy_window_wake();
}

// For C code that sends a message to `update`.
void oxy_window_add_message(const uint8_t *json, size_t len) { oxy_window_add(MESSAGES, json, len); }

// The length of the oldest one, or -1 when there is none.
int64_t oxy_window_next(uint32_t kind) {
    lock();
    int64_t len = kind < KINDS && waiting[kind].first ? (int64_t)waiting[kind].first->len : -1;
    unlock();
    return len;
}

bool oxy_window_has_message(void) { return oxy_window_next(MESSAGES) >= 0; }
bool oxy_window_has_change(void) { return oxy_window_next(WINDOWS) >= 0 || oxy_window_next(EDITS) >= 0; }

// Moves the oldest one into `out`, which must have exactly that length.
void oxy_window_take(uint32_t kind, uint8_t *out, size_t len) {
    lock();
    Message *m = kind < KINDS ? waiting[kind].first : NULL;
    if (m && m->len == len) waiting[kind].first = m->next; else m = NULL;
    unlock();
    if (!m) return;
    memcpy(out, m->text, len);
    free(m);
}
