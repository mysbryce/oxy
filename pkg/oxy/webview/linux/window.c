// One window: how it is made, and what happens when it closes.
#include "webview.h"

static void window_closed(GtkWidget *widget, gpointer data) {
    (void)widget;
    Window *w = data;
    w->window = NULL;
    w->view = NULL;
    if (w != app.first) return;
    for (Window *other = w->next; other; other = other->next) if (other->window) gtk_window_close(GTK_WINDOW(other->window));
}

// Shows a window with the app's page in it, and adds it to the others.
Window *oxy_webview_create_window(const char *id, const char *title, const char *script, int width, int height, bool title_bar, bool transparent) {
    Window *w = g_new0(Window, 1);
    w->id = g_strdup(id), w->width = width, w->height = height;
    if (app.first) w->next = app.first->next, app.first->next = w; else app.first = w;

    WebKitUserContentManager *content = oxy_webview_listen(w, script);
    w->view = g_object_new(WEBKIT_TYPE_WEB_VIEW, "web-context", app.context, "network-session", app.session, "user-content-manager", content, "default-content-security-policy", app.policy, NULL);
    g_object_unref(content);

    w->window = gtk_window_new();
    g_signal_connect(w->window, "destroy", G_CALLBACK(window_closed), w);
    gtk_window_set_title(GTK_WINDOW(w->window), title);
    gtk_window_set_default_size(GTK_WINDOW(w->window), width, height);
    if (!app.testing) oxy_webview_place(w);
    // `oxy.desktop` puts the menu bar above the page.
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_widget_set_vexpand(GTK_WIDGET(w->view), true);
    gtk_box_append(GTK_BOX(box), GTK_WIDGET(w->view));
    gtk_window_set_child(GTK_WINDOW(w->window), box);
    oxy_webview_start_frame(w, title_bar, transparent);
    oxy_webview_start_rules(w);
    webkit_settings_set_enable_developer_extras(webkit_web_view_get_settings(w->view), !app.built);
    webkit_web_view_load_uri(w->view, app.address);
    gtk_window_present(GTK_WINDOW(w->window));
    return w;
}
