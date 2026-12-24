// Opening the app again shows the window that is open already. GTK asks over D-Bus whether another one was first.
#include "webview.h"

// From the package `oxy`, for links such as `my-app://open`.
void oxy_window_add_link(const char *text);
bool oxy_window_is_link(const char *text);
bool oxy_window_argument(char *out, size_t room);

static GtkApplication *mine; // kept until the program ends

static void show_again(GApplication *a, gpointer unused) {
    (void)a, (void)unused;
    if (app.first && app.first->window) gtk_window_present(GTK_WINDOW(app.first->window));
}

// Another start brought a link, such as `my-app://open`.
static void open_links(GApplication *a, GFile **links, int n, const char *hint, gpointer unused) {
    (void)hint;
    for (int i = 0; i < n; i++) {
        char *link = g_file_get_uri(links[i]);
        oxy_window_add_link(link);
        g_free(link);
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
    g_signal_connect(a, "open", G_CALLBACK(open_links), NULL);
    if (!g_application_register(G_APPLICATION(a), NULL, NULL) || !g_application_get_is_remote(G_APPLICATION(a))) return mine = a, true;
    char link[4096];
    if (oxy_window_argument(link, sizeof link) && oxy_window_is_link(link)) {
        GFile *file = g_file_new_for_uri(link);
        g_application_open(G_APPLICATION(a), &file, 1, "");
        g_object_unref(file);
    } else g_application_activate(G_APPLICATION(a));
    g_dbus_connection_flush_sync(g_application_get_dbus_connection(G_APPLICATION(a)), NULL, NULL);
    g_object_unref(a);
    return false;
}
