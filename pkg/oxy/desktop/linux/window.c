// The window that the person uses, and what the buttons of its title bar do. They need a window that GTK made, so they do nothing in a native app.
#include <gtk/gtk.h>

// The window that the person uses now, or any other. Returns NULL when there is no GTK window. Otherwise free it with
// `g_object_unref`.
GtkWindow *oxy_desktop_window(void) {
    if (!gtk_is_initialized()) return NULL;
    GListModel *all = gtk_window_get_toplevels();
    for (guint i = 0; i < g_list_model_get_n_items(all); i++) {
        GtkWindow *window = g_list_model_get_item(all, i);
        if (gtk_window_is_active(window)) return window;
        g_object_unref(window);
    }
    return g_list_model_get_item(all, 0);
}

void oxy_desktop_minimize(void) {
    g_autoptr(GtkWindow) window = oxy_desktop_window();
    if (window) gtk_window_minimize(window);
}

void oxy_desktop_toggle_maximize(void) {
    g_autoptr(GtkWindow) window = oxy_desktop_window();
    if (!window) return;
    if (gtk_window_is_maximized(window)) gtk_window_unmaximize(window);
    else if (gtk_window_get_resizable(window)) gtk_window_maximize(window);
}

bool oxy_desktop_is_maximized(void) {
    g_autoptr(GtkWindow) window = oxy_desktop_window();
    return window && gtk_window_is_maximized(window);
}

static gboolean close_now(gpointer window) {
    gtk_window_close(window);
    return G_SOURCE_REMOVE;
}

// Later, because the app's `update` is still running.
void oxy_desktop_close(void) {
    GtkWindow *window = oxy_desktop_window();
    if (window) g_idle_add_full(G_PRIORITY_DEFAULT, close_now, window, g_object_unref);
}
