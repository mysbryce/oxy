// Shared by the C files for Linux, which use GTK 4 and WebKitGTK 6.0.
#pragma once
#include "../queue.h"
#include <webkit/webkit.h>

// shortcut: one webview window per program, make this a per-window allocation when Oxy opens several
typedef struct App {
    GtkWidget *window; // NULL once the window has closed
    WebKitWebView *view;
    char *folder; // NULL when `address` is a web address
    char *address;
    char *sites;  // the websites that the app lists, each with a space before and after it
    char *policy; // the same, as the page's Content Security Policy
    bool built;  // the page is next to the program, as `oxy build` puts it
    guint timer; // 0 when `oxy_webview_limit` is not counting
    bool timed_out;
} App;

#define app oxy_webview_app
extern App app;

// frame.c
extern const char OXY_WEBVIEW_DRAG[];
void oxy_webview_listen_for_drag(WebKitUserContentManager *content, const char *world);
void oxy_webview_start_frame(bool title_bar, bool transparent);

// page.c
int32_t oxy_webview_find_page(const char *page);
void oxy_webview_serve_folder(WebKitWebContext *context);

// bridge.c
WebKitUserContentManager *oxy_webview_listen(const char *script);

// place.c
void oxy_webview_place(const char *id, int width, int height);

// rules.c
void oxy_webview_start_rules(void);
