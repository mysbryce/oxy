// Calls from the page to Blood, and the answers. Only the app's own site may call.
//
// WebKitGTK does not say which site a message comes from, and every frame of a page could send one. So only the relay
// below can send: it runs in a script world of its own, which pages cannot reach, and stops at once on another site.
// The page talks to it with events on its own window, where a frame from another site cannot send any.
#include "webview.h"

#define WORLD "oxy"

static const char RELAY[] =
    "(() => {\n"
    "  const own = new URL(decodeURIComponent('%s'));\n"
    "  if (location.protocol !== own.protocol || location.host !== own.host) return;\n"
    "  window.addEventListener('oxy-call', (event) => webkit.messageHandlers.oxy.postMessage(String(event.detail)));\n"
    "  globalThis.answer = (json) => window.dispatchEvent(new CustomEvent('oxy-answer', { detail: json }));\n"
    "%s"
    "})();";

static void message_received(WebKitUserContentManager *content, JSCValue *message, gpointer window) {
    (void)content;
    char *text = jsc_value_to_string(message);
    char *room = text ? oxy_webview_add_call(window, strlen(text)) : NULL;
    if (room) memcpy(room, text, strlen(text));
    g_free(text);
}

// Gives every page the relay and `script`. Frames inside a page get neither.
WebKitUserContentManager *oxy_webview_listen(Window *w, const char *script) {
    WebKitUserContentManager *content = webkit_user_content_manager_new();
    g_signal_connect(content, "script-message-received::oxy", G_CALLBACK(message_received), w);
    webkit_user_content_manager_register_script_message_handler(content, "oxy", WORLD);

    oxy_webview_listen_for_drag(w, content, WORLD);

    char *address = g_uri_escape_string(app.address, NULL, false), *source = g_strdup_printf(RELAY, address, OXY_WEBVIEW_DRAG);
    WebKitUserScript *relay = webkit_user_script_new_for_world(source, WEBKIT_USER_CONTENT_INJECT_TOP_FRAME, WEBKIT_USER_SCRIPT_INJECT_AT_DOCUMENT_START, WORLD, NULL, NULL);
    WebKitUserScript *for_page = webkit_user_script_new(script, WEBKIT_USER_CONTENT_INJECT_TOP_FRAME, WEBKIT_USER_SCRIPT_INJECT_AT_DOCUMENT_START, NULL, NULL);
    webkit_user_content_manager_add_script(content, relay);
    webkit_user_content_manager_add_script(content, for_page);
    webkit_user_script_unref(relay), webkit_user_script_unref(for_page);
    g_free(address), g_free(source);
    return content;
}

// Waits for the next call from a page. Returns its length in bytes, or -1 once the app's own window has closed.
int64_t oxy_webview_next(void) {
    oxy_webview_caller = NULL;
    while (!oxy_webview_first_call) {
        if (!app.first || !app.first->window) return -1;
        if (oxy_window_has_change()) return -3;
        oxy_webview_follow_colors();
        // The window goes first, so that it still works when an app keeps sending itself messages.
        bool message = oxy_window_has_message();
        if (!g_main_context_iteration(NULL, !message) && message) return -2;
    }
    return (int64_t)oxy_webview_first_call->len;
}

// Sends JSON to the page of a window. Only the app's own site has `answer`, so another website cannot read it.
static void send_json(const Window *w, const uint8_t *json, size_t len) {
    if (!w || !w->view) return;
    char *text = g_strndup((const char *)json, len);
    GVariantDict arguments;
    g_variant_dict_init(&arguments, NULL);
    g_variant_dict_insert(&arguments, "json", "s", text);
    webkit_web_view_call_async_javascript_function(w->view, "globalThis.answer?.(json)", -1, g_variant_dict_end(&arguments), WORLD, NULL, NULL, NULL, NULL);
    g_free(text);
}

// Answers the call that Blood took last.
void oxy_webview_reply(const uint8_t *json, size_t len) { send_json(oxy_webview_caller, json, len); }

// Sends JSON to every page, or to every page except the one that `oxy_webview_reply` answers.
void oxy_webview_tell(const uint8_t *json, size_t len, bool all) {
    for (const Window *w = app.first; w; w = w->next) if (all || w != oxy_webview_caller) send_json(w, json, len);
}
