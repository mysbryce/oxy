// `oxy.send_after`: a timer for each message that waits.
#include "webview.h"

typedef struct Later {
    struct Later *next;
    UINT_PTR timer;
    size_t len;
    uint8_t json[];
} Later;
static Later *waiting;

static void CALLBACK on_time(HWND window, UINT message, UINT_PTR timer, DWORD now) {
    (void)window, (void)message, (void)now;
    KillTimer(NULL, timer);
    for (Later **at = &waiting; *at; at = &(*at)->next) {
        if ((*at)->timer != timer) continue;
        Later *l = *at;
        *at = l->next;
        oxy_window_add_message(l->json, l->len);
        free(l);
        return;
    }
}

void oxy_webview_send_later(uint64_t ms, const uint8_t *json, size_t len) {
    Later *l = malloc(sizeof *l + len);
    if (!l) return;
    memcpy(l->json, json, len);
    l->len = len, l->next = waiting;
    l->timer = SetTimer(NULL, 0, (UINT)min(ms, USER_TIMER_MAXIMUM), on_time);
    if (l->timer) waiting = l; else free(l);
}
