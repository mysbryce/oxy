// The window, and the functions that Blood calls to open and close it.
#include "webview.h"

App app;

static void window_closed(void) {
    app.window = NULL;
    app.view = NULL;
}

// WebKitGTK runs pages in a sandbox made by `bwrap`, and stops the app when that fails. Ubuntu 24.04 does not let most
// programs make one. So this runs the test that WebKitGTK itself does inside containers, and goes on without a sandbox.
static void check_sandbox(void) {
    char *test[] = {"/usr/bin/bwrap", "--ro-bind", "/", "/", "--proc", "/proc", "--dev", "/dev", "--unshare-all", "true", NULL};
    int status = 0;
    if (g_spawn_sync(NULL, test, NULL, G_SPAWN_STDERR_TO_DEV_NULL, NULL, NULL, NULL, NULL, &status, NULL) && g_spawn_check_wait_status(status, NULL)) return;
    g_printerr("oxy: this system does not allow WebKitGTK's sandbox, so the page runs without it\n");
    g_setenv("WEBKIT_DISABLE_SANDBOX_THIS_IS_DANGEROUS", "1", false);
}

static int32_t open_window(const char *id, const char *title, const char *page, const char *script, float width, float height, bool title_bar, bool transparent) {
    g_set_prgname(id); // the desktop matches the window with the app's icon by this name
    if (!gtk_init_check()) return OXY_FAILED;
    int32_t found = oxy_webview_find_page(page);
    if (found != OXY_OK) return found;

    check_sandbox();
    WebKitWebContext *context = webkit_web_context_new();
    if (app.folder) oxy_webview_serve_folder(context);
    char *data = g_build_filename(g_get_user_data_dir(), id, "webview", NULL);
    char *cache = g_build_filename(g_get_user_cache_dir(), id, "webview", NULL);
    WebKitNetworkSession *session = webkit_network_session_new(data, cache);
    WebKitUserContentManager *content = oxy_webview_listen(script);
    app.view = g_object_new(WEBKIT_TYPE_WEB_VIEW, "web-context", context, "network-session", session, "user-content-manager", content, NULL);
    g_object_unref(context), g_object_unref(session), g_object_unref(content);
    g_free(data), g_free(cache);

    app.window = gtk_window_new();
    g_signal_connect(app.window, "destroy", G_CALLBACK(window_closed), NULL);
    gtk_window_set_title(GTK_WINDOW(app.window), title);
    gtk_window_set_default_size(GTK_WINDOW(app.window), (int)width, (int)height);
    gtk_window_set_child(GTK_WINDOW(app.window), GTK_WIDGET(app.view));
    oxy_webview_start_frame(title_bar, transparent);
    webkit_web_view_load_uri(app.view, app.address);
    gtk_window_present(GTK_WINDOW(app.window));
    return OXY_OK;
}

// Shows the window. Always follow with `oxy_webview_close`, also after a failure.
int32_t oxy_webview_open(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent) {
    char *texts[] = {g_strndup((const char *)id, id_len), g_strndup((const char *)title, title_len), g_strndup((const char *)page, page_len), g_strndup((const char *)script, script_len)};
    int32_t result = open_window(texts[0], texts[1], texts[2], texts[3], width, height, title_bar, transparent);
    for (size_t i = 0; i < G_N_ELEMENTS(texts); i++) g_free(texts[i]);
    return result;
}

// Frees everything. Returns 0: GTK has no error codes, so a window that cannot open has code 0 as well.
int32_t oxy_webview_close(void) {
    if (app.window) gtk_window_destroy(GTK_WINDOW(app.window));
    oxy_webview_drop_calls();
    g_free(app.folder), g_free(app.address);
    app = (App){0};
    return 0;
}
