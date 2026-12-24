// What the buttons of a title bar do. They need a window that GTK made, so they do nothing in a native app.
#include <gtk/gtk.h>

// Returns NULL when there is no GTK window. Otherwise free it with `g_object_unref`.
static GtkWindow *app_window(void) {
    return gtk_is_initialized() ? g_list_model_get_item(gtk_window_get_toplevels(), 0) : NULL;
}

void oxy_desktop_minimize(void) {
    g_autoptr(GtkWindow) window = app_window();
    if (window) gtk_window_minimize(window);
}

void oxy_desktop_toggle_maximize(void) {
    g_autoptr(GtkWindow) window = app_window();
    if (!window) return;
    if (gtk_window_is_maximized(window)) gtk_window_unmaximize(window);
    else gtk_window_maximize(window);
}

static gboolean close_now(gpointer window) {
    gtk_window_close(window);
    return G_SOURCE_REMOVE;
}

// Later, because the app's `update` is still running.
void oxy_desktop_close(void) {
    GtkWindow *window = app_window();
    if (window) g_idle_add_full(G_PRIORITY_DEFAULT, close_now, window, g_object_unref);
}
