// What the C files of the Windows webview share. The COM calls live in C because a Blood package that
// apps depend on may not make them itself. Everything runs on the thread that calls `oxy_webview_open`.
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <urlmon.h>
#include "WebView2.h"

// Keep these in step with `open` in `webview.blood`.
enum { OXY_OK = 0, OXY_NO_RUNTIME = 1, OXY_NO_PAGE = 2, OXY_UNSAFE_PAGE = 3, OXY_FAILED = 4 };

typedef struct Call {
    struct Call *next;
    size_t len;
    uint8_t text[]; // UTF-8, not NUL-terminated
} Call;

// shortcut: one webview window per program, make this a per-window allocation when Oxy opens several
typedef struct App {
    HWND window;
    ICoreWebView2Controller *controller;
    ICoreWebView2 *view;
    wchar_t *folder; // NULL when `address` is a web address
    wchar_t *address;
    wchar_t *script; // runs in every page before the page's own code
    IUri *site;      // `address`, parsed; only pages from this site may call Blood
    Call *first, *last;
    wchar_t *page;   // what the app asked for; `address` may point into it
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

// page.c
int32_t oxy_webview_find_page(wchar_t *page);

// browser.c
HRESULT oxy_webview_start_browser(const wchar_t *id);

// bridge.c
HRESULT oxy_webview_listen(ICoreWebView2 *view);

// WebView2's callbacks are static objects here, so counting references would do nothing.
static inline ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }
