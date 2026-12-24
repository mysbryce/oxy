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
    ICoreWebView2Controller *controller;
    ICoreWebView2 *view;
    wchar_t *folder; // NULL when `address` is a web address
    wchar_t *address;
    wchar_t *script; // runs in every page before the page's own code
    IUri *site;      // `address`, parsed; only pages from this site may call Blood
    wchar_t *page;   // what the app asked for; `address` may point into it
    bool title_bar, transparent;
    wchar_t *test_folder; // the page's data during a test, and NULL in a real app
    HANDLE test_browser;
    bool com;
    HRESULT error;
    bool closing; // WebView2 can still call back while the window closes, with an "aborted" error
} App;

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

// browser.c
HRESULT oxy_webview_start_browser(const wchar_t *id, bool testing);
void oxy_webview_end_test(void);

// bridge.c
HRESULT oxy_webview_listen(ICoreWebView2 *view);

// WebView2's callbacks are static objects here, so counting references would do nothing.
static inline ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }
