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

// shortcut: one webview window per program, make this a per-window allocation when Oxy opens several
typedef struct App {
    HWND window;
    HWND edge; // over the top of the page, when there is no title bar
    ICoreWebView2Environment *environment;
    ICoreWebView2Controller *controller;
    int tries; // to get the controller
    ICoreWebView2 *view;
    wchar_t *folder; // NULL when `address` is a web address
    bool built;      // the page is next to the program, as `oxy build` puts it
    wchar_t *address;
    wchar_t *script; // runs in every page before the page's own code
    IUri *site;      // `address`, parsed; only pages from this site may call Blood
    wchar_t *page;   // what the app asked for; `address` may point into it
    bool title_bar, transparent;
    wchar_t *sites;  // the websites that the app lists, each with a space before and after it
    wchar_t *policy; // the same, as the page's Content Security Policy
    wchar_t *data;        // the folder with the page's data
    wchar_t *test_folder; // the same during a test, and NULL in a real app
    HANDLE test_browser;
    bool com;
    HRESULT error;
    bool closing; // WebView2 can still call back while the window closes, with an "aborted" error
} App;

// The window's timers.
enum { OXY_LIMIT = 1, OXY_TRY_AGAIN };

// Every C name in an app shares one list, so a name used by more than one file starts with `oxy_webview_`.
#define app oxy_webview_app
extern App app;

// window.c
wchar_t *oxy_webview_to_wide(const uint8_t *text, size_t len);
HRESULT oxy_webview_give_up(HRESULT hr);
void oxy_webview_fit(void);

// frame.c
LRESULT oxy_webview_cover_title_bar(HWND window, WPARAM w, LPARAM l);
void oxy_webview_fit_edge(int width);
HRESULT oxy_webview_start_frame(ICoreWebView2 *view);

// page.c
int32_t oxy_webview_find_page(wchar_t *page);
HRESULT oxy_webview_choose_tools(ICoreWebView2 *view);

// browser.c
HRESULT oxy_webview_start_browser(const wchar_t *id, bool testing);
HRESULT oxy_webview_try_browser(void);
void oxy_webview_end_test(void);

// bridge.c
HRESULT oxy_webview_listen(ICoreWebView2 *view);
bool oxy_webview_is_own_site(const wchar_t *address);

// rules.c
HRESULT oxy_webview_start_rules(ICoreWebView2 *view);
void oxy_webview_cut_network(void);
void oxy_webview_restore_switches(void);

// WebView2's callbacks are static objects here, so counting references would do nothing.
static inline ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }
