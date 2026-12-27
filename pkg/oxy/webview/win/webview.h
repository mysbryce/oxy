// What the C files of the Windows webview share. The COM calls live in C because a Blood package that
// apps depend on may not make them itself. Everything runs on the thread that calls `oxy_webview_open`.
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <urlmon.h>
#include "WebView2.h"
#include "../queue.h"

// One window. WebView2 can call back after a window has closed, so this stays in memory until the program ends.
typedef struct Window {
    struct Window *next;
    wchar_t *id;
    HWND window; // NULL once it has closed
    HWND edge;   // over the top of the page, when there is no title bar
    ICoreWebView2Controller *controller;
    ICoreWebView2 *view;
    wchar_t *script; // runs in every page of this window before the page's own code
    bool title_bar, transparent;
    // WebView2's callbacks for this window. They find it with `OWNER`.
    ICoreWebView2CreateCoreWebView2ControllerCompletedHandler on_controller;
    ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler on_script;
    ICoreWebView2WebMessageReceivedEventHandler on_call;
    ICoreWebView2ContentLoadingEventHandler on_load;
    bool loaded; // a page has been here before
} Window;

// From the package `oxy`: brings a window to the front, also from the tray.
void oxy_window_show(HWND window);

#define OWNER(self, field) CONTAINING_RECORD(self, Window, field)

// What all windows share.
typedef struct App {
    Window *first; // the app's own window. The others follow it, and close with it
    ICoreWebView2Environment *environment;
    bool ready; // the browser has started for the first window, so the others can have a page too
    int tries;  // to start it
    wchar_t *folder; // NULL when `address` is a web address
    bool built;      // the page is next to the program, as `oxy build` puts it
    wchar_t *address;
    IUri *site;      // `address`, parsed; only pages from this site may call Blood
    wchar_t *page;   // what the app asked for; `address` may point into it
    wchar_t *sites;  // the websites that the app lists, each with a space before and after it
    wchar_t *policy; // the same, as the page's Content Security Policy
    wchar_t *view_policy; // the same for a `View`, where `own_scripts_only` does not count
    wchar_t *data;        // the folder with the page's data
    wchar_t *test_folder; // the same during a test, and NULL in a real app
    HANDLE test_browser;
    bool com;
    HRESULT error;
} App;

// The timers of the first window.
enum { OXY_LIMIT = 1, OXY_TRY_AGAIN };

// Every C name in an app shares one list, so a name used by more than one file starts with `oxy_webview_`.
#define app oxy_webview_app
extern App app;

// window.c
wchar_t *oxy_webview_to_wide(const uint8_t *text, size_t len);
Window *oxy_webview_create_window(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent);
HRESULT oxy_webview_give_up(Window *w, HRESULT hr);
void oxy_webview_fit(Window *w);

// frame.c
LRESULT oxy_webview_cover_title_bar(HWND window, WPARAM w, LPARAM l);
void oxy_webview_fit_edge(Window *w, int width);
HRESULT oxy_webview_start_frame(Window *w);

// page.c
int32_t oxy_webview_find_page(wchar_t *page);
HRESULT oxy_webview_choose_tools(ICoreWebView2 *view);

// browser.c
HRESULT oxy_webview_start_browser(const wchar_t *id, bool testing);
HRESULT oxy_webview_try_browser(void);
void oxy_webview_start_page(Window *w);
void oxy_webview_end_test(void);

// bridge.c
HRESULT oxy_webview_listen(Window *w);
bool oxy_webview_is_own_site(const wchar_t *address);
// drop.c
void oxy_webview_take_files(ICoreWebView2WebMessageReceivedEventArgs *args);

// rules.c
HRESULT oxy_webview_start_rules(ICoreWebView2 *view, const wchar_t *policy);
bool oxy_webview_is_listed(const wchar_t *address);

// view.c
typedef struct View View;
void oxy_webview_close_views(const Window *w);
void oxy_webview_fit_views(const Window *w);
void oxy_webview_views_moved(const Window *w);

// runtime.c
HRESULT oxy_webview_find_runtime(void);
HRESULT oxy_webview_start_runtime(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *done);

// network.c
void oxy_webview_cut_network(void);
extern ICoreWebView2EnvironmentOptions oxy_webview_options;

// WebView2's callbacks are static objects here, or part of a `Window`, so counting references would do nothing.
static inline ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }
