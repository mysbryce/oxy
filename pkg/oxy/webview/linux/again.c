// Opening the app again shows the window that is open already. GTK asks over D-Bus whether another one was first.
#include "webview.h"

// From the package `oxy`, for links such as `my-app://open`, and for files.
void oxy_window_add_link(const char *text);
bool oxy_window_is_link(const char *text);
bool oxy_window_argument(int which, char *out, size_t room);
bool oxy_window_has_files(void);
void oxy_window_add_file(const char *path);
char *oxy_window_file_argument(int which, bool *more);

static GtkApplication *mine; // kept until the program ends

static void show_again(GApplication *a, gpointer unused) {
    (void)a, (void)unused;
    if (app.first && app.first->window) gtk_window_present(GTK_WINDOW(app.first->window));
}

// Another start brought a link, such as `my-app://open`, or files.
static void open_all(GApplication *a, GFile **all, int n, const char *hint, gpointer unused) {
    (void)hint;
    for (int i = 0; i < n; i++) {
        char *path = g_file_get_path(all[i]), *link = g_file_get_uri(all[i]);
        if (path) oxy_window_add_file(path); else oxy_window_add_link(link);
        g_free(path), g_free(link);
    }
    show_again(a, unused);
}

// False when the app is open already. Under `oxy dev` every start opens a window, because the open one can be an older
// version. Without D-Bus, every start is the first one.
bool oxy_webview_first(const uint8_t *id, size_t len) {
    if (mine || g_getenv("OXY_DEV") || !gtk_init_check()) return true;
    // A D-Bus name has stricter rules than our `id`: no part may be empty or start with a digit.
    char *text = g_strndup((const char *)id, len), *name = g_strdup_printf("oxy.app_%s", g_strdelimit(text, ".", '_'));
    GtkApplication *a = gtk_application_new(name, G_APPLICATION_HANDLES_OPEN);
    g_free(text), g_free(name);
    g_signal_connect(a, "activate", G_CALLBACK(show_again), NULL);
    g_signal_connect(a, "open", G_CALLBACK(open_all), NULL);
    if (!g_application_register(G_APPLICATION(a), NULL, NULL) || !g_application_get_is_remote(G_APPLICATION(a))) return mine = a, true;
    GPtrArray *all = g_ptr_array_new_with_free_func(g_object_unref);
    char link[4096];
    if (oxy_window_argument(1, link, sizeof link) && oxy_window_is_link(link)) g_ptr_array_add(all, g_file_new_for_uri(link));
    bool more = oxy_window_has_files();
    for (int i = 1; more; i++) {
        char *path = oxy_window_file_argument(i, &more);
        if (path) g_ptr_array_add(all, g_file_new_for_path(path));
        free(path);
    }
    if (all->len) g_application_open(G_APPLICATION(a), (GFile **)all->pdata, (int)all->len, ""); else g_application_activate(G_APPLICATION(a));
    g_ptr_array_unref(all);
    g_dbus_connection_flush_sync(g_application_get_dbus_connection(G_APPLICATION(a)), NULL, NULL);
    g_object_unref(a);
    return false;
}
