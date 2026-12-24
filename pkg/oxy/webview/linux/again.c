// Opening the app again shows the window that is open already. GTK asks over D-Bus whether another one was first.
#include "webview.h"

static GtkApplication *mine; // kept until the program ends

static void show_again(GApplication *a, gpointer unused) {
    (void)a, (void)unused;
    if (app.first && app.first->window) gtk_window_present(GTK_WINDOW(app.first->window));
}

// False when the app is open already. Under `oxy dev` every start opens a window, because the open one can be an older
// version. Without D-Bus, every start is the first one.
bool oxy_webview_first(const uint8_t *id, size_t len) {
    if (mine || g_getenv("OXY_DEV") || !gtk_init_check()) return true;
    // A D-Bus name has stricter rules than our `id`: no part may be empty or start with a digit.
    char *text = g_strndup((const char *)id, len), *name = g_strdup_printf("oxy.app_%s", g_strdelimit(text, ".", '_'));
    GtkApplication *a = gtk_application_new(name, G_APPLICATION_DEFAULT_FLAGS);
    g_free(text), g_free(name);
    g_signal_connect(a, "activate", G_CALLBACK(show_again), NULL);
    if (!g_application_register(G_APPLICATION(a), NULL, NULL) || !g_application_get_is_remote(G_APPLICATION(a))) return mine = a, true;
    g_application_activate(G_APPLICATION(a));
    g_dbus_connection_flush_sync(g_application_get_dbus_connection(G_APPLICATION(a)), NULL, NULL);
    g_object_unref(a);
    return false;
}
