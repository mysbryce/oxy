// The functions that Blood calls to open and close the windows of an app.
#include "webview.h"

App app;

// WebKitGTK runs pages in a sandbox made by `bwrap`, and stops the app when that fails. Ubuntu 24.04 does not let most
// programs make one. So this runs the test that WebKitGTK itself does inside containers, and goes on without a sandbox.
static void check_sandbox(void) {
    char *test[] = {"/usr/bin/bwrap", "--ro-bind", "/", "/", "--proc", "/proc", "--dev", "/dev", "--unshare-all", "true", NULL};
    int status = 0;
    if (g_spawn_sync(NULL, test, NULL, G_SPAWN_STDERR_TO_DEV_NULL, NULL, NULL, NULL, NULL, &status, NULL) && g_spawn_check_wait_status(status, NULL)) return;
    g_printerr("oxy: this system does not allow WebKitGTK's sandbox, so the page runs without it\n");
    g_setenv("WEBKIT_DISABLE_SANDBOX_THIS_IS_DANGEROUS", "1", false);
}

static int32_t open_app(const char *id, const char *title, const char *page, const char *script, float width, float height, bool title_bar, bool transparent) {
    g_set_prgname(id); // the desktop matches the window with the app's icon by this name
    if (!gtk_init_check()) return OXY_FAILED;
    oxy_webview_follow_colors();
    int32_t found = oxy_webview_find_page(page);
    if (found != OXY_OK) return found;

    check_sandbox();
    app.context = webkit_web_context_new();
    if (app.folder) oxy_webview_serve_folder(app.context);
    char *data = g_build_filename(g_get_user_data_dir(), id, "webview", NULL);
    char *cache = g_build_filename(g_get_user_cache_dir(), id, "webview", NULL);
    // A test starts without the app's saved data, and throws away what the page saves.
    app.session = app.testing ? webkit_network_session_new_ephemeral() : webkit_network_session_new(data, cache);
    g_free(data), g_free(cache);
    oxy_webview_create_window(id, title, script, (int)width, (int)height, title_bar, transparent);
    return OXY_OK;
}

// Opens the app's own window. Always follow with `oxy_webview_close`, also after a failure.
int32_t oxy_webview_open(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent, const uint8_t *sites, size_t sites_len, const uint8_t *policy, size_t policy_len, const uint8_t *view_policy, size_t view_policy_len, bool testing) {
    char *texts[] = {g_strndup((const char *)id, id_len), g_strndup((const char *)title, title_len), g_strndup((const char *)page, page_len), g_strndup((const char *)script, script_len)};
    app.sites = g_strndup((const char *)sites, sites_len), app.policy = g_strndup((const char *)policy, policy_len), app.view_policy = g_strndup((const char *)view_policy, view_policy_len), app.testing = testing;
    int32_t result = open_app(texts[0], texts[1], texts[2], texts[3], width, height, title_bar, transparent);
    for (size_t i = 0; i < G_N_ELEMENTS(texts); i++) g_free(texts[i]);
    return result;
}

static Window *find_window(const uint8_t *id, size_t len) {
    Window *w = app.first;
    while (w && !(w->window && strlen(w->id) == len && memcmp(w->id, id, len) == 0)) w = w->next;
    return w;
}

// Opens one more window for the same page. False when the window with this id only came to the front.
bool oxy_webview_open_more(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent) {
    Window *open = find_window(id, id_len);
    if (open) return gtk_window_present(GTK_WINDOW(open->window)), false;
    if (!app.first || !app.first->window) return false;
    char *texts[] = {g_strndup((const char *)id, id_len), g_strndup((const char *)title, title_len), g_strndup((const char *)script, script_len)};
    oxy_webview_create_window(texts[0], texts[1], texts[2], (int)width, (int)height, title_bar, transparent);
    for (size_t i = 0; i < G_N_ELEMENTS(texts); i++) g_free(texts[i]);
    return true;
}

void oxy_webview_close_one(const uint8_t *id, size_t len) {
    Window *w = find_window(id, len);
    if (w) gtk_window_close(GTK_WINDOW(w->window));
    if (w && w->window) gtk_window_destroy(GTK_WINDOW(w->window)); // it only went to the tray
}

// Every window shows its page again, for `oxy dev`.
void oxy_webview_reload(void) {
    for (const Window *w = app.first; w; w = w->next) if (w->window && w->view) webkit_web_view_reload(w->view);
}

bool oxy_webview_is_open(const uint8_t *id, size_t len) { return find_window(id, len); }

bool oxy_webview_has_more(void) {
    for (const Window *w = app.first ? app.first->next : NULL; w; w = w->next) if (w->window) return true;
    return false;
}

static gboolean out_of_time(gpointer unused) {
    (void)unused;
    app.timer = 0, app.timed_out = true;
    if (app.first && app.first->window) gtk_window_destroy(GTK_WINDOW(app.first->window));
    return G_SOURCE_REMOVE;
}

// Closes the app after this many seconds, unless this is called again before. For tests.
void oxy_webview_limit(uint32_t seconds) {
    if (app.timer) g_source_remove(app.timer);
    app.timer = g_timeout_add_seconds(seconds, out_of_time, NULL);
}

// Closes every window and frees everything. Returns 0, or 1 when `oxy_webview_limit` closed the app. GTK has no error codes.
int32_t oxy_webview_close(void) {
    if (app.timer) g_source_remove(app.timer);
    const int32_t result = app.timed_out;
    if (app.first && app.first->window) gtk_window_destroy(GTK_WINDOW(app.first->window));
    oxy_webview_drop_calls();
    g_clear_object(&app.context);
    g_clear_object(&app.session);
    g_free(app.folder), g_free(app.address), g_free(app.sites), g_free(app.policy), g_free(app.view_policy);
    app = (App){0};
    return result;
}
