// Shared by the C files for Linux, which use GTK 4 and WebKitGTK 6.0.
#pragma once
#include "../queue.h"
#include <webkit/webkit.h>

// One window. A page can still send something while its window closes, so this stays in memory until the program ends.
typedef struct Window {
    struct Window *next;
    char *id;
    GtkWidget *window; // NULL once it has closed
    WebKitWebView *view;
    GtkOverlay *over; // around the page, for each `View` in front of it
    bool loaded; // a page has been here before
    int width, height; // as the app asked for them
} Window;

// What all windows share.
typedef struct App {
    Window *first; // the app's own window. The others follow it, and close with it
    WebKitWebContext *context;
    WebKitNetworkSession *session;
    bool testing;
    char *folder; // NULL when `address` is a web address
    char *address;
    char *sites;  // the websites that the app lists, each with a space before and after it
    char *policy; // the same, as the page's Content Security Policy
    char *view_policy; // the same for a `View`, where `own_scripts_only` does not count
    bool built;  // the page is next to the program, as `oxy build` puts it
    guint timer; // 0 when `oxy_webview_limit` is not counting
    bool timed_out;
} App;

#define app oxy_webview_app
extern App app;

// window.c
Window *oxy_webview_create_window(const char *id, const char *title, const char *script, int width, int height, bool title_bar, bool transparent);
void oxy_webview_keep_keyboard(WebKitWebView *view);

// frame.c
extern const char OXY_WEBVIEW_DRAG[];
void oxy_webview_listen_for_drag(Window *w, WebKitUserContentManager *content, const char *world);
void oxy_webview_start_frame(Window *w, bool title_bar, bool transparent);

// page.c
int32_t oxy_webview_find_page(const char *page);
void oxy_webview_serve_folder(WebKitWebContext *context);

// bridge.c
WebKitUserContentManager *oxy_webview_listen(Window *w, const char *script);

// In `color.c`: gives GTK and the page what the app or the desktop wants, when it has changed.
void oxy_webview_follow_colors(void);
// place.c
void oxy_webview_place(Window *w);

// rules.c
void oxy_webview_start_rules(WebKitWebView *view, bool is_page);
bool oxy_webview_is_listed(const char *address);

// view.c
void oxy_webview_start_views(Window *w);
void oxy_webview_close_views(const Window *w);
void oxy_webview_fit_views(const Window *w);

// drop.c
void oxy_webview_start_drops(Window *w);
