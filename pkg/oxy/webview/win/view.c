// `oxy.webview.View`: another website over a part of the page. It is a browser view of its own, which gets the rules of the
// `websites` but neither Oxy's script nor somebody who listens to its messages, so it cannot call the app.
// Run `tests/windows.ps1 bridge` after any change: it attacks this file.
#include "webview.h"
#include <math.h>
#include <stdio.h>

// WebView2 can call back after a view has closed, so this stays in memory until the program ends, as a `Window` does.
struct View {
    struct View *next;
    Window *in;
    char *name;
    HWND host; // the place in the window. NULL once the view has closed
    ICoreWebView2Controller *controller;
    ICoreWebView2 *view;
    wchar_t *address; // where it goes once the browser is ready
    float x, y, width, height;
    bool hidden, ruled, loading, scrolls;
    UINT64 load; // the number of the newest load. 0 until the browser has given one
    float left, top; // where to scroll after it has loaded
    ICoreWebView2CreateCoreWebView2ControllerCompletedHandler on_controller;
    ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler on_rules;
    ICoreWebView2NavigationStartingEventHandler on_loading;
    ICoreWebView2NavigationCompletedEventHandler on_loaded;
    ICoreWebView2MoveFocusRequestedEventHandler on_leave;
};
static View *views;
#define OF(self, field) CONTAINING_RECORD(self, View, field)

#define HANDLER(function, type) \
    static HRESULT STDMETHODCALLTYPE function##_query(type *self, REFIID id, void **out) { \
        bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_##type); \
        *out = known ? self : NULL; \
        return known ? S_OK : E_NOINTERFACE; \
    } \
    static type##Vtbl function##_calls = {function##_query, (ULONG(STDMETHODCALLTYPE *)(type *))keep, (ULONG(STDMETHODCALLTYPE *)(type *))keep, function}

static View *find(const uint8_t *name, size_t len) {
    View *v = views;
    while (v && !(v->host && strlen(v->name) == len && !memcmp(v->name, name, len))) v = v->next;
    return v;
}

// Puts the view where the page wants it. The page counts in its own pixels, which its zoom changes.
static void fit(View *v) {
    double zoom = 1;
    if (v->in->controller) ICoreWebView2Controller_get_ZoomFactor(v->in->controller, &zoom);
    const double scale = GetDpiForWindow(v->in->window) / 96.0 * zoom;
    const int left = (int)lround(v->x * scale), top = (int)lround(v->y * scale);
    const RECT inside = {0, 0, max((int)lround((v->x + v->width) * scale) - left, 0), max((int)lround((v->y + v->height) * scale) - top, 0)};
    SetWindowPos(v->host, HWND_TOP, left, top, inside.right, inside.bottom, SWP_NOACTIVATE | (v->hidden ? SWP_HIDEWINDOW : SWP_SHOWWINDOW));
    if (v->in->edge) SetWindowPos(v->in->edge, HWND_TOP, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
    if (!v->controller) return;
    ICoreWebView2Controller_put_Bounds(v->controller, inside);
    ICoreWebView2Controller_put_ZoomFactor(v->controller, zoom);
    ICoreWebView2Controller_put_IsVisible(v->controller, !v->hidden);
}

static void scroll_now(View *v) {
    wchar_t script[96];
    v->scrolls = false;
    swprintf_s(script, ARRAYSIZE(script), L"scrollTo(%.1f, %.1f)", v->left, v->top);
    ICoreWebView2_ExecuteScript(v->view, script, NULL);
}

static HRESULT STDMETHODCALLTYPE loading(ICoreWebView2NavigationStartingEventHandler *self, ICoreWebView2 *view, ICoreWebView2NavigationStartingEventArgs *args) {
    (void)view;
    return ICoreWebView2NavigationStartingEventArgs_get_NavigationId(args, &OF(self, on_loading)->load);
}
HANDLER(loading, ICoreWebView2NavigationStartingEventHandler);

static HRESULT STDMETHODCALLTYPE loaded(ICoreWebView2NavigationCompletedEventHandler *self, ICoreWebView2 *view, ICoreWebView2NavigationCompletedEventArgs *args) {
    (void)view;
    View *v = OF(self, on_loaded);
    UINT64 load = 0;
    COREWEBVIEW2_WEB_ERROR_STATUS error = COREWEBVIEW2_WEB_ERROR_STATUS_UNKNOWN;
    ICoreWebView2NavigationCompletedEventArgs_get_NavigationId(args, &load);
    ICoreWebView2NavigationCompletedEventArgs_get_WebErrorStatus(args, &error);
    // Another address has taken its place. This can come before that one has started.
    if (load != v->load || error == COREWEBVIEW2_WEB_ERROR_STATUS_CONNECTION_ABORTED || error == COREWEBVIEW2_WEB_ERROR_STATUS_OPERATION_CANCELED) return S_OK;
    v->loading = false;
    if (v->view && v->scrolls) scroll_now(v);
    return S_OK;
}
HANDLER(loaded, ICoreWebView2NavigationCompletedEventHandler);

// The Tab key has passed the last link, or the first one.
static HRESULT STDMETHODCALLTYPE leave(ICoreWebView2MoveFocusRequestedEventHandler *self, ICoreWebView2Controller *controller, ICoreWebView2MoveFocusRequestedEventArgs *args) {
    (void)controller;
    View *v = OF(self, on_leave);
    COREWEBVIEW2_MOVE_FOCUS_REASON reason = COREWEBVIEW2_MOVE_FOCUS_REASON_NEXT;
    ICoreWebView2MoveFocusRequestedEventArgs_get_Reason(args, &reason);
    if (v->in->controller) ICoreWebView2Controller_MoveFocus(v->in->controller, reason);
    return ICoreWebView2MoveFocusRequestedEventArgs_put_Handled(args, TRUE);
}
HANDLER(leave, ICoreWebView2MoveFocusRequestedEventHandler);

static void go(View *v) {
    v->loading = true, v->load = 0;
    ICoreWebView2_Navigate(v->view, v->address);
}

// The website may load only now, because the browser has its rules.
static HRESULT STDMETHODCALLTYPE rules(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *self, HRESULT hr, LPCWSTR unused) {
    (void)unused;
    View *v = OF(self, on_rules);
    if (!v->view) return S_OK;
    if (FAILED(hr)) return DestroyWindow(v->host), hr;
    v->ruled = true;
    return go(v), S_OK;
}
HANDLER(rules, ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler);

static HRESULT start(View *v) {
    EventRegistrationToken token;
    ICoreWebView2Settings *settings = NULL;
    HRESULT hr = ICoreWebView2Controller_get_CoreWebView2(v->controller, &v->view);
    if (SUCCEEDED(hr)) hr = oxy_webview_choose_tools(v->view);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_get_Settings(v->view, &settings);
    if (SUCCEEDED(hr)) hr = ICoreWebView2Settings_put_IsWebMessageEnabled(settings, FALSE);
    if (settings) ICoreWebView2Settings_Release(settings);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NavigationStarting(v->view, &v->on_loading, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NavigationCompleted(v->view, &v->on_loaded, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2Controller_add_MoveFocusRequested(v->controller, &v->on_leave, &token);
    if (SUCCEEDED(hr)) hr = oxy_webview_start_rules(v->view, app.view_policy);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(v->view, L"0", &v->on_rules); // the answer comes after that of the rules
    return hr;
}

static HRESULT STDMETHODCALLTYPE ready(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, HRESULT hr, ICoreWebView2Controller *controller) {
    View *v = OF(self, on_controller);
    if (!v->host) return controller ? ICoreWebView2Controller_Close(controller) : S_OK;
    if (SUCCEEDED(hr)) {
        ICoreWebView2Controller_AddRef(controller);
        v->controller = controller;
        hr = start(v);
    }
    if (FAILED(hr)) return DestroyWindow(v->host), hr;
    fit(v);
    return S_OK;
}
HANDLER(ready, ICoreWebView2CreateCoreWebView2ControllerCompletedHandler);

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_NCCREATE) SetWindowLongPtrW(window, GWLP_USERDATA, (LONG_PTR)((const CREATESTRUCTW *)l)->lpCreateParams);
    View *v = (View *)GetWindowLongPtrW(window, GWLP_USERDATA);
    if (message == WM_DESTROY && v) {
        v->host = NULL;
        if (v->view) ICoreWebView2_Release(v->view);
        if (v->controller) ICoreWebView2Controller_Close(v->controller), ICoreWebView2Controller_Release(v->controller);
        v->view = NULL, v->controller = NULL;
    }
    return DefWindowProcW(window, message, w, l);
}

bool oxy_webview_view_navigate(const uint8_t *name, size_t len, const uint8_t *address, size_t address_len) {
    wchar_t *to = oxy_webview_to_wide(address, address_len);
    if (!to || !oxy_webview_is_listed(to)) return free(to), false;
    View *v = find(name, len);
    if (!v) return free(to), true;
    free(v->address);
    v->address = to, v->scrolls = false;
    if (v->ruled) go(v);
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
    if (!in || !in->window || !app.environment) return NULL;
    WNDCLASSEXW class = {.cbSize = sizeof class, .lpfnWndProc = on_message, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"OxyView", .hbrBackground = GetSysColorBrush(COLOR_WINDOW)};
    RegisterClassExW(&class);
    View *v = calloc(1, sizeof *v);
    if (!v || !(v->name = calloc(len + 1, 1))) return free(v), NULL;
    memcpy(v->name, name, len);
    v->in = in, v->loading = true;
    v->on_controller.lpVtbl = &ready_calls, v->on_rules.lpVtbl = &rules_calls, v->on_loading.lpVtbl = &loading_calls, v->on_loaded.lpVtbl = &loaded_calls, v->on_leave.lpVtbl = &leave_calls;
    v->host = CreateWindowExW(0, class.lpszClassName, L"", WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 0, 0, in->window, NULL, class.hInstance, v);
    v->next = views, views = v;
    return v->host ? v : NULL;
}

bool oxy_webview_view_open(const uint8_t *name, size_t len, const uint8_t *address, size_t address_len, float x, float y, float width, float height) {
    wchar_t *to = oxy_webview_to_wide(address, address_len);
    const bool listed = to && oxy_webview_is_listed(to);
    free(to);
    if (!listed) return false;
    View *v = find(name, len);
    const bool is_new = !v;
    if (is_new && !(v = make(name, len))) return true;
    v->hidden = false;
    oxy_webview_view_navigate(name, len, address, address_len);
    oxy_webview_view_place(name, len, x, y, width, height);
    if (is_new && FAILED(ICoreWebView2Environment_CreateCoreWebView2Controller(app.environment, v->host, &v->on_controller))) DestroyWindow(v->host);
    return true;
}

void oxy_webview_view_scroll(const uint8_t *name, size_t len, float x, float y) {
    View *v = find(name, len);
    if (!v) return;
    v->left = x, v->top = y, v->scrolls = true;
    if (v->view && !v->loading) scroll_now(v);
}

// The page gets the keyboard back from a view that goes away, or nobody would have it.
static void give_back(const View *v) { if (GetActiveWindow() == v->in->window) SetFocus(v->in->window); }

void oxy_webview_view_show(const uint8_t *name, size_t len, bool on) {
    View *v = find(name, len);
    if (!v) return;
    v->hidden = !on;
    fit(v);
    if (!on) give_back(v);
}

void oxy_webview_view_focus(const uint8_t *name, size_t len) {
    View *v = find(name, len);
    if (v && v->controller && !v->hidden) ICoreWebView2Controller_MoveFocus(v->controller, COREWEBVIEW2_MOVE_FOCUS_REASON_NEXT);
}

void oxy_webview_view_close(const uint8_t *name, size_t len) {
    View *v = find(name, len);
    if (v) DestroyWindow(v->host), give_back(v);
}

// What happens to a window happens to its views.
void oxy_webview_close_views(const Window *w) { for (View *v = views; v; v = v->next) if (v->host && v->in == w) DestroyWindow(v->host); }
void oxy_webview_fit_views(const Window *w) { for (View *v = views; v; v = v->next) if (v->host && v->in == w) fit(v); }
void oxy_webview_views_moved(const Window *w) { for (View *v = views; v; v = v->next) if (v->controller && v->in == w) ICoreWebView2Controller_NotifyParentWindowPositionChanged(v->controller); }
