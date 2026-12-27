// `oxy.webview.View`: another website over a part of the page. It is a web view of its own, which gets the rules of the `websites`
// but neither Oxy's scripts nor our message handler, so it cannot call the app.
// Run `tests/linux.py bridge` after any change: it attacks this file.
#include "webview.h"
#include <math.h>

typedef struct View {
    struct View *next;
    Window *in;
    char *name;
    WebKitWebView *view; // NULL once it has closed
    float x, y, width, height;
    float left, top; // where to scroll after it has loaded
    bool loading, started, ended, scrolls;
} View;
static View *views;

static View *find(const uint8_t *name, size_t len) {
    View *v = views;
    while (v && !(v->view && strlen(v->name) == len && !memcmp(v->name, name, len))) v = v->next;
    return v;
}

static int pixels(double points) { return (int)lround(CLAMP(points, -G_MAXINT16, G_MAXINT16)); }

// Puts the view where the page wants it. The page counts in its own pixels, which its zoom changes. GTK alone would make the
// view as high as the website.
static gboolean place(GtkOverlay *over, GtkWidget *widget, GdkRectangle *at, gpointer unused) {
    (void)over, (void)unused;
    const View *v = views;
    while (v && (!v->view || GTK_WIDGET(v->view) != widget)) v = v->next;
    if (!v) return false;
    const double zoom = webkit_web_view_get_zoom_level(v->view);
    at->x = pixels(v->x * zoom), at->y = pixels(v->y * zoom);
    at->width = MAX(pixels((v->x + v->width) * zoom) - at->x, 1), at->height = MAX(pixels((v->y + v->height) * zoom) - at->y, 1);
    return true;
}

// Puts the page into what holds its views.
void oxy_webview_start_views(Window *w) {
    w->over = GTK_OVERLAY(gtk_overlay_new());
    gtk_overlay_set_child(w->over, GTK_WIDGET(w->view));
    gtk_widget_set_vexpand(GTK_WIDGET(w->over), true);
    g_signal_connect(w->over, "get-child-position", G_CALLBACK(place), NULL);
}

static void fit(const View *v) {
    if (v->in->view) webkit_web_view_set_zoom_level(v->view, webkit_web_view_get_zoom_level(v->in->view));
    gtk_widget_queue_allocate(GTK_WIDGET(v->in->over));
}

static void scroll_now(View *v) {
    char left[G_ASCII_DTOSTR_BUF_SIZE], top[G_ASCII_DTOSTR_BUF_SIZE]; // with a point in every language
    g_autofree char *script = g_strdup_printf("scrollTo(%s, %s)", g_ascii_dtostr(left, sizeof left, v->left), g_ascii_dtostr(top, sizeof top, v->top));
    v->scrolls = false;
    webkit_web_view_evaluate_javascript(v->view, script, -1, NULL, NULL, NULL, NULL, NULL);
}

static void loaded(WebKitWebView *view, WebKitLoadEvent event, gpointer data) {
    (void)view;
    View *v = data;
    if (event == WEBKIT_LOAD_STARTED) v->started = true;
    if (event == WEBKIT_LOAD_FINISHED) {
        bool before = v->ended || !v->started; // the load before this one, which this one has ended
        v->ended = false;
        if (before) return;
    }
    v->loading = event != WEBKIT_LOAD_FINISHED;
    if (!v->loading && v->scrolls) scroll_now(v);
}

// WebKit says this right before the end of a load that another one has replaced, with more than one kind of error. After any
// other error it loads a page that shows the error, and that page counts.
static gboolean failed(WebKitWebView *view, WebKitLoadEvent event, const char *address, GError *error, gpointer data) {
    (void)view, (void)event, (void)address, (void)error;
    ((View *)data)->ended = true;
    return FALSE;
}

static void gone(GtkWidget *widget, gpointer data) {
    (void)widget;
    ((View *)data)->view = NULL;
}

static void close_view(View *v) { gtk_overlay_remove_overlay(v->in->over, GTK_WIDGET(v->view)); }

bool oxy_webview_view_navigate(const uint8_t *name, size_t len, const uint8_t *address, size_t address_len) {
    g_autofree char *to = g_strndup((const char *)address, address_len);
    if (!oxy_webview_is_listed(to)) return false;
    View *v = find(name, len);
    if (!v) return true;
    v->loading = true, v->started = v->scrolls = false;
    webkit_web_view_load_uri(v->view, to);
    return true;
}

void oxy_webview_view_place(const uint8_t *name, size_t len, float x, float y, float width, float height) {
    View *v = find(name, len);
    if (!v) return;
    v->x = x, v->y = y, v->width = width, v->height = height;
    fit(v);
}

static View *make(const uint8_t *name, size_t len) {
    Window *in = oxy_webview_caller;
    if (!in || !in->window) in = app.first;
    if (!in || !in->window) return NULL;
    View *v = g_new0(View, 1);
    v->in = in, v->name = g_strndup((const char *)name, len);
    v->view = g_object_new(WEBKIT_TYPE_WEB_VIEW, "web-context", app.context, "network-session", app.session, "default-content-security-policy", app.view_policy, NULL);
    webkit_settings_set_enable_developer_extras(webkit_web_view_get_settings(v->view), !app.built);
    g_signal_connect(v->view, "load-changed", G_CALLBACK(loaded), v);
    g_signal_connect(v->view, "load-failed", G_CALLBACK(failed), v);
    g_signal_connect(v->view, "destroy", G_CALLBACK(gone), v);
    oxy_webview_start_rules(v->view, false);
    oxy_webview_keep_keyboard(v->view);
    v->next = views, views = v;
    gtk_overlay_add_overlay(in->over, GTK_WIDGET(v->view));
    gtk_overlay_set_clip_overlay(in->over, GTK_WIDGET(v->view), true);
    return v;
}

bool oxy_webview_view_open(const uint8_t *name, size_t len, const uint8_t *address, size_t address_len, float x, float y, float width, float height) {
    g_autofree char *to = g_strndup((const char *)address, address_len);
    if (!oxy_webview_is_listed(to)) return false;
    View *v = find(name, len);
    if (!v && !(v = make(name, len))) return true;
    gtk_widget_set_visible(GTK_WIDGET(v->view), true);
    oxy_webview_view_place(name, len, x, y, width, height);
    return oxy_webview_view_navigate(name, len, address, address_len);
}

void oxy_webview_view_scroll(const uint8_t *name, size_t len, float x, float y) {
    View *v = find(name, len);
    if (!v) return;
    v->left = x, v->top = y, v->scrolls = true;
    if (!v->loading) scroll_now(v);
}

// The page gets the keyboard back from a view that goes away.
static void give_back(const View *v) { if (v->in->view) gtk_widget_grab_focus(GTK_WIDGET(v->in->view)); }

void oxy_webview_view_show(const uint8_t *name, size_t len, bool on) {
    View *v = find(name, len);
    if (!v) return;
    gtk_widget_set_visible(GTK_WIDGET(v->view), on);
    if (!on) give_back(v);
}

void oxy_webview_view_focus(const uint8_t *name, size_t len) {
    View *v = find(name, len);
    if (v) gtk_widget_grab_focus(GTK_WIDGET(v->view));
}

void oxy_webview_view_close(const uint8_t *name, size_t len) {
    View *v = find(name, len);
    if (v) close_view(v), give_back(v);
}

void oxy_webview_close_views(const Window *w) { for (View *v = views; v; v = v->next) if (v->view && v->in == w) close_view(v); }
void oxy_webview_fit_views(const Window *w) { for (View *v = views; v; v = v->next) if (v->view && v->in == w) fit(v); }
