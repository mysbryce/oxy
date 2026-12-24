// The Windows webview window. The COM calls live here because a Blood package that apps depend on
// may not make them itself. Everything runs on the thread that calls `oxy_webview_open`.
//
// Calls from the page wait in a queue that Blood empties with `oxy_webview_next`. C never calls Blood,
// so apps have no callbacks to approve.
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <urlmon.h>
#include "WebView2.h"

// Keep these in step with `webview.blood`.
enum { OXY_OK = 0, OXY_NO_RUNTIME = 1, OXY_NO_PAGE = 2, OXY_UNSAFE_PAGE = 3, OXY_FAILED = 4 };

typedef struct Call {
    struct Call *next;
    size_t len;
    uint8_t text[]; // UTF-8, not NUL-terminated
} Call;

// shortcut: one webview window per program, make this a per-window allocation when Oxy opens several
static struct {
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
} app;

static wchar_t *to_wide(const uint8_t *text, size_t len) {
    int n = len > INT_MAX ? 0 : MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, NULL, 0);
    wchar_t *out = calloc((size_t)n + 1, sizeof *out);
    if (out && n) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, out, n);
    return out;
}

// Closes the window and lets `oxy_webview_close` report `hr`.
static HRESULT give_up(HRESULT hr) {
    app.error = hr;
    DestroyWindow(app.window);
    return hr;
}

static void fit(void) {
    RECT r;
    if (app.controller && GetClientRect(app.window, &r)) ICoreWebView2Controller_put_Bounds(app.controller, r);
}

// True when `address` has the same scheme, host and port as the app's own page.
static bool is_own_site(const wchar_t *address) {
    IUri *uri = NULL;
    BSTR scheme = NULL, host = NULL, own_scheme = NULL, own_host = NULL;
    DWORD port = 0, own_port = 0;
    bool same = address && SUCCEEDED(CreateUri(address, Uri_CREATE_CANONICALIZE, 0, &uri))
        && IUri_GetSchemeName(uri, &scheme) == S_OK && IUri_GetSchemeName(app.site, &own_scheme) == S_OK
        && IUri_GetHost(uri, &host) == S_OK && IUri_GetHost(app.site, &own_host) == S_OK
        && IUri_GetPort(uri, &port) == S_OK && IUri_GetPort(app.site, &own_port) == S_OK
        && wcscmp(scheme, own_scheme) == 0 && wcscmp(host, own_host) == 0 && port == own_port;
    SysFreeString(scheme), SysFreeString(host), SysFreeString(own_scheme), SysFreeString(own_host);
    if (uri) IUri_Release(uri);
    return same;
}

// The callbacks below are static objects, so counting references would do nothing.
static ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }

static HRESULT STDMETHODCALLTYPE message_query(ICoreWebView2WebMessageReceivedEventHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2WebMessageReceivedEventHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE message_received(ICoreWebView2WebMessageReceivedEventHandler *self, ICoreWebView2 *view, ICoreWebView2WebMessageReceivedEventArgs *args) {
    (void)self, (void)view;
    LPWSTR source = NULL, text = NULL;
    // Another website shown in this window must not reach the app's functions.
    if (SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs_get_Source(args, &source)) && is_own_site(source)
        && SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs_TryGetWebMessageAsString(args, &text))) {
        int n = WideCharToMultiByte(CP_UTF8, 0, text, (int)wcslen(text), NULL, 0, NULL, NULL);
        Call *call = n > 0 ? malloc(sizeof *call + (size_t)n) : NULL;
        if (call) {
            WideCharToMultiByte(CP_UTF8, 0, text, (int)wcslen(text), (char *)call->text, n, NULL, NULL);
            call->next = NULL;
            call->len = (size_t)n;
            if (app.last) app.last->next = call; else app.first = call;
            app.last = call;
        }
    }
    CoTaskMemFree(source);
    CoTaskMemFree(text);
    return S_OK;
}

static ICoreWebView2WebMessageReceivedEventHandler on_page_message = {
    &(ICoreWebView2WebMessageReceivedEventHandlerVtbl){
        message_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2WebMessageReceivedEventHandler *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2WebMessageReceivedEventHandler *))keep,
        message_received,
    }};

static HRESULT STDMETHODCALLTYPE controller_query(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE controller_ready(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, HRESULT hr, ICoreWebView2Controller *controller) {
    (void)self;
    if (app.closing) return S_OK;
    if (FAILED(hr)) return give_up(hr);
    ICoreWebView2Controller_AddRef(controller);
    app.controller = controller;
    fit();

    ICoreWebView2 *view = NULL;
    hr = ICoreWebView2Controller_get_CoreWebView2(controller, &view);
    if (FAILED(hr)) return give_up(hr);
    if (app.folder) {
        ICoreWebView2_3 *view3 = NULL;
        hr = ICoreWebView2_QueryInterface(view, &IID_ICoreWebView2_3, (void **)&view3);
        if (SUCCEEDED(hr)) {
            // Other websites may not read the app's files.
            hr = ICoreWebView2_3_SetVirtualHostNameToFolderMapping(view3, L"app.localhost", app.folder, COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY_CORS);
            ICoreWebView2_3_Release(view3);
        }
    }
    EventRegistrationToken token;
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_WebMessageReceived(view, &on_page_message, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, app.script, NULL);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_Navigate(view, app.address);
    app.view = view;
    return FAILED(hr) ? give_up(hr) : S_OK;
}

static ICoreWebView2CreateCoreWebView2ControllerCompletedHandler on_controller = {
    &(ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl){
        controller_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *))keep,
        controller_ready,
    }};

static HRESULT STDMETHODCALLTYPE environment_query(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE environment_ready(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *self, HRESULT hr, ICoreWebView2Environment *environment) {
    (void)self;
    if (app.closing) return S_OK;
    if (SUCCEEDED(hr)) hr = ICoreWebView2Environment_CreateCoreWebView2Controller(environment, app.window, &on_controller);
    return FAILED(hr) ? give_up(hr) : S_OK;
}

static ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler on_environment = {
    &(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl){
        environment_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *))keep,
        environment_ready,
    }};

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l) {
    switch (message) {
    case WM_SIZE:
        if (w != SIZE_MINIMIZED) fit();
        return 0;
    case WM_MOVE:
        if (app.controller) ICoreWebView2Controller_NotifyParentWindowPositionChanged(app.controller);
        return 0;
    case WM_SETFOCUS:
        if (app.controller) ICoreWebView2Controller_MoveFocus(app.controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
        return 0;
    case WM_DPICHANGED: {
        const RECT *r = (const RECT *)l;
        SetWindowPos(window, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_DESTROY:
        app.closing = true;
        if (app.view) {
            ICoreWebView2_Release(app.view);
            app.view = NULL;
        }
        if (app.controller) {
            ICoreWebView2Controller_Close(app.controller);
            ICoreWebView2Controller_Release(app.controller);
            app.controller = NULL;
        }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, w, l);
}

// `%LOCALAPPDATA%\<id>\WebView2`: the default is next to the program, which fails in Program Files.
static wchar_t *data_folder(const wchar_t *id) {
    PWSTR base = NULL;
    wchar_t *out = NULL;
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &base))) {
        size_t n = wcslen(base) + wcslen(id) + sizeof "\\\\WebView2";
        out = calloc(n, sizeof *out);
        if (out) swprintf_s(out, n, L"%ls\\%ls\\WebView2", base, id);
    }
    CoTaskMemFree(base);
    return out;
}

// Sets `app.folder`, `app.address` and `app.site`.
static int32_t find_page(wchar_t *page) {
    if (wcsncmp(page, L"http://", 7) == 0 || wcsncmp(page, L"https://", 8) == 0) {
        app.address = page;
    } else {
        DWORD n = GetFullPathNameW(page, 0, NULL, NULL);
        app.folder = calloc((size_t)n + sizeof "\\index.html", sizeof *app.folder);
        if (!n || !app.folder || !GetFullPathNameW(page, n, app.folder, NULL)) return OXY_NO_PAGE;
        size_t end = wcslen(app.folder);
        wcscpy_s(app.folder + end, sizeof "\\index.html", L"\\index.html");
        DWORD found = GetFileAttributesW(app.folder);
        app.folder[end] = 0;
        if (found == INVALID_FILE_ATTRIBUTES || found & FILE_ATTRIBUTE_DIRECTORY) return OXY_NO_PAGE;
        app.address = L"https://app.localhost/index.html";
    }
    BSTR host = NULL;
    if (FAILED(CreateUri(app.address, Uri_CREATE_CANONICALIZE, 0, &app.site)) || IUri_GetHost(app.site, &host) != S_OK) return OXY_NO_PAGE;
    // Anyone on the network can change a plain http page, and this page may call the app's functions.
    bool local = wcscmp(host, L"localhost") == 0 || wcscmp(host, L"127.0.0.1") == 0 || wcscmp(host, L"::1") == 0 || wcscmp(host, L"[::1]") == 0;
    SysFreeString(host);
    return local || wcsncmp(app.address, L"https://", 8) == 0 ? OXY_OK : OXY_UNSAFE_PAGE;
}

static int32_t open_window(const wchar_t *id, const wchar_t *title, wchar_t *page, float width, float height) {
    LPWSTR version = NULL;
    app.error = GetAvailableCoreWebView2BrowserVersionString(NULL, &version);
    CoTaskMemFree(version);
    if (FAILED(app.error)) return OXY_NO_RUNTIME;
    int32_t found = find_page(page);
    if (found != OXY_OK) return found;

    WNDCLASSEXW class = {
        .cbSize = sizeof class,
        .lpfnWndProc = on_message,
        .hInstance = GetModuleHandleW(NULL),
        .hCursor = LoadCursorW(NULL, IDC_ARROW),
        .hIcon = LoadIconW(NULL, IDI_APPLICATION),
        .hbrBackground = GetSysColorBrush(COLOR_WINDOW),
        .lpszClassName = L"OxyWebview",
    };
    RegisterClassExW(&class);
    app.window = CreateWindowExW(0, class.lpszClassName, title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, class.hInstance, NULL);
    if (!app.window) return app.error = HRESULT_FROM_WIN32(GetLastError()), OXY_FAILED;

    UINT dpi = GetDpiForWindow(app.window);
    RECT r = {0, 0, (LONG)(width * (float)dpi / 96), (LONG)(height * (float)dpi / 96)};
    AdjustWindowRectExForDpi(&r, WS_OVERLAPPEDWINDOW, FALSE, 0, dpi);
    SetWindowPos(app.window, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);
    ShowWindow(app.window, SW_SHOWDEFAULT);

    wchar_t *data = data_folder(id);
    HRESULT hr = data ? CreateCoreWebView2EnvironmentWithOptions(NULL, data, NULL, &on_environment) : E_OUTOFMEMORY;
    free(data);
    if (FAILED(hr)) give_up(hr);
    return OXY_OK;
}

// Shows the window. Always follow with `oxy_webview_close`, also after a failure.
int32_t oxy_webview_open(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, const uint8_t *script, size_t script_len, float width, float height) {
    app.error = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(app.error)) return OXY_FAILED;
    app.com = true;
    app.page = to_wide(page, page_len);
    app.script = to_wide(script, script_len);
    wchar_t *wide_id = to_wide(id, id_len), *wide_title = to_wide(title, title_len);
    app.error = E_OUTOFMEMORY;
    int32_t result = wide_id && wide_title && app.page && app.script ? open_window(wide_id, wide_title, app.page, width, height) : OXY_FAILED;
    free(wide_id), free(wide_title);
    return result;
}

// Waits for the next call from the page. Returns its length in bytes, or -1 once the window has closed.
int64_t oxy_webview_next(void) {
    MSG m;
    while (!app.first) {
        if (GetMessageW(&m, NULL, 0, 0) <= 0) return -1;
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return (int64_t)app.first->len;
}

// Moves that call into `out`, which must have exactly the length `oxy_webview_next` returned.
void oxy_webview_take(uint8_t *out, size_t len) {
    Call *call = app.first;
    if (!call || call->len != len) return;
    memcpy(out, call->text, len);
    app.first = call->next;
    if (!app.first) app.last = NULL;
    free(call);
}

// Sends JSON to the page, unless the window has closed or moved to another website since the call.
void oxy_webview_reply(const uint8_t *json, size_t len) {
    LPWSTR source = NULL;
    if (!app.view) return;
    if (SUCCEEDED(ICoreWebView2_get_Source(app.view, &source)) && is_own_site(source)) {
        wchar_t *text = to_wide(json, len);
        if (text) ICoreWebView2_PostWebMessageAsJson(app.view, text);
        free(text);
    }
    CoTaskMemFree(source);
}

// Frees everything. Returns the Windows error that stopped the window, or 0.
int32_t oxy_webview_close(void) {
    HRESULT error = FAILED(app.error) ? app.error : 0;
    for (Call *call = app.first, *next; call; call = next) next = call->next, free(call);
    if (app.site) IUri_Release(app.site);
    free(app.folder), free(app.page), free(app.script);
    if (app.com) CoUninitialize();
    app = (typeof(app)){0};
    return error;
}
