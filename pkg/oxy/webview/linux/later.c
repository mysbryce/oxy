// `oxy.send_after`: a timer for each message that waits.
#include "webview.h"

static gboolean on_time(gpointer json) {
    size_t len = 0;
    const uint8_t *data = g_bytes_get_data(json, &len);
    oxy_window_add_message(data, len);
    return G_SOURCE_REMOVE;
}

void oxy_webview_send_later(uint64_t ms, const uint8_t *json, size_t len) {
    g_timeout_add_full(G_PRIORITY_DEFAULT, (guint)MIN(ms, G_MAXUINT), on_time, g_bytes_new(json, len), (GDestroyNotify)g_bytes_unref);
}
