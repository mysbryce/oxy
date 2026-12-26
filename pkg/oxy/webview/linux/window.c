// One window: how it is made, and what happens when it closes.
#include "webview.h"

// From the package `oxy`.
bool oxy_window_closes_to_tray(void);
bool oxy_window_limits(int *width, int *height);

// With `close_to_tray`, the app's own window only hides while its icon is in the tray. `tray.c` in `oxy.desktop` leaves the mark.
static gboolean hide_instead(GtkWindow *window, gpointer data) {
    bool hide = data == app.first && oxy_window_closes_to_tray() && g_object_get_data(G_OBJECT(gtk_widget_get_display(GTK_WIDGET(window))), "oxy-tray-icon");
    g_object_set_data(G_OBJECT(window), "oxy-in-tray", GINT_TO_POINTER(hide));
    if (hide) gtk_widget_set_visible(GTK_WIDGET(window), false);
    return hide;
}

static void window_closed(GtkWidget *widget, gpointer data) {
    (void)widget;
    Window *w = data;
    w->window = NULL;
    w->view = NULL;
    if (w != app.first) return;
    for (Window *other = w->next; other; other = other->next) if (other->window) gtk_window_close(GTK_WINDOW(other->window));
}

void oxy_window_maximized(bool now); // in `oxy`
static void maximized(GObject *window, GParamSpec *unused, gpointer data) {
    (void)unused;
    if (data == app.first) oxy_window_maximized(gtk_window_is_maximized(GTK_WINDOW(window)));
}

static double zoom = 1;
void oxy_webview_zoom(float asked) {
    zoom = asked;
    for (Window *w = app.first; w; w = w->next) if (w->view) webkit_web_view_set_zoom_level(w->view, zoom), oxy_webview_fit_views(w);
}

// A page that loads again knows nothing of the views that the page before has opened.
static void page_loads(WebKitWebView *view, WebKitLoadEvent event, gpointer data) {
    (void)view;
    Window *w = data;
    if (event != WEBKIT_LOAD_COMMITTED) return;
    if (w->loaded) oxy_webview_close_views(w);
    w->loaded = true;
}

// WebKitGTK has a hidden text field in each web view, for its own use. After the last link, the Tab key would go into it, and what people type then is lost.
void oxy_webview_keep_keyboard(WebKitWebView *view) {
    for (GtkWidget *child = gtk_widget_get_first_child(GTK_WIDGET(view)); child; child = gtk_widget_get_next_sibling(child)) gtk_widget_set_can_focus(child, false);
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
    g_signal_connect(w->window, "notify::maximized", G_CALLBACK(maximized), w);
    gtk_window_set_title(GTK_WINDOW(w->window), title);
    gtk_window_set_default_size(GTK_WINDOW(w->window), width, height);
    int least_width, least_height;
    bool resizable = oxy_window_limits(&least_width, &least_height);
    if (!resizable) least_width = width, least_height = height; // GTK then makes the window as small as its content
    gtk_widget_set_size_request(GTK_WIDGET(w->view), least_width > 0 ? least_width : -1, least_height > 0 ? least_height : -1);
    gtk_window_set_resizable(GTK_WINDOW(w->window), resizable);
    if (!app.testing) oxy_webview_place(w);
    g_signal_connect(w->window, "close-request", G_CALLBACK(hide_instead), w); // after the size is saved
    // `oxy.desktop` puts the menu bar above the page.
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
        oxy_webview_start_views(w);
    gtk_box_append(GTK_BOX(box), GTK_WIDGET(w->over));
    gtk_window_set_child(GTK_WINDOW(w->window), box);
    oxy_webview_start_frame(w, title_bar, transparent);
    oxy_webview_start_rules(w->view, true);
    oxy_webview_keep_keyboard(w->view);
    g_signal_connect(w->view, "load-changed", G_CALLBACK(page_loads), w);
    oxy_webview_start_drops(w);
    webkit_settings_set_enable_developer_extras(webkit_web_view_get_settings(w->view), !app.built);
    webkit_web_view_set_zoom_level(w->view, zoom);
    webkit_web_view_load_uri(w->view, app.address);
    gtk_window_present(GTK_WINDOW(w->window));
    return w;
}
