// Calls from the page that wait for Blood. Blood empties the queue with `oxy_webview_next` and `oxy_webview_take`.
// C never calls Blood, so apps have no callbacks to approve.
#include "queue.h"
#include <stdlib.h>
#include <string.h>

Call *oxy_webview_first_call;
void *oxy_webview_caller;
static Call *last;

char *oxy_webview_add_call(void *from, size_t len) {
    Call *call = malloc(sizeof *call + len);
    if (!call) return NULL;
    call->next = NULL;
    call->from = from, call->len = len;
    if (oxy_webview_first_call) last->next = call; else oxy_webview_first_call = call;
    last = call;
    return call->text;
}

static void drop_first(void) {
    Call *call = oxy_webview_first_call;
    oxy_webview_first_call = call->next;
    free(call);
}

// Moves the oldest call into `out`, which must have exactly the length `oxy_webview_next` returned.
void oxy_webview_take(uint8_t *out, size_t len) {
    if (!oxy_webview_first_call || oxy_webview_first_call->len != len) return;
    memcpy(out, oxy_webview_first_call->text, len);
    oxy_webview_caller = oxy_webview_first_call->from;
    drop_first();
}

void oxy_webview_drop_calls(void) {
    while (oxy_webview_first_call) drop_first();
    oxy_webview_caller = NULL;
}
