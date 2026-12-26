// One window: how it is made, what Windows tells it, and how it closes.
#include "webview.h"

wchar_t *oxy_webview_to_wide(const uint8_t *text, size_t len) {
    int n = len > INT_MAX ? 0 : MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, NULL, 0);
    wchar_t *out = calloc((size_t)n + 1, sizeof *out);
    if (out && n) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, out, n);
    return out;
}

// Closes the window. For the app's own window, `oxy_webview_close` reports `hr`.
HRESULT oxy_webview_give_up(Window *w, HRESULT hr) {
    if (w == app.first) app.error = hr;
    DestroyWindow(w->window);
    return hr;
}

void oxy_webview_fit(Window *w) {
    RECT r;
    if (!w->controller || !GetClientRect(w->window, &r)) return;
    ICoreWebView2Controller_put_Bounds(w->controller, r);
    oxy_webview_fit_edge(w, r.right);
    oxy_webview_fit_views(w);
}

static void closed(Window *w) {
    oxy_webview_close_views(w);
    w->window = NULL, w->edge = NULL;
    if (w->view) ICoreWebView2_Release(w->view);
    w->view = NULL;
    if (w->controller) ICoreWebView2Controller_Close(w->controller), ICoreWebView2Controller_Release(w->controller);
    w->controller = NULL;
    if (w != app.first) return;
    for (Window *other = w->next; other; other = other->next) if (other->window) DestroyWindow(other->window);
    if (app.environment) ICoreWebView2Environment_Release(app.environment);
    app.environment = NULL, app.ready = false;
    PostQuitMessage(0);
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l) {
    if (message == WM_NCCREATE) SetWindowLongPtrW(window, GWLP_USERDATA, (LONG_PTR)((const CREATESTRUCTW *)l)->lpCreateParams);
    Window *self = (Window *)GetWindowLongPtrW(window, GWLP_USERDATA);
    if (!self) return DefWindowProcW(window, message, w, l);
    switch (message) {
    case WM_NCCREATE:
        self->window = window;
        break;
    case WM_NCCALCSIZE:
        if (!self->title_bar) return oxy_webview_cover_title_bar(window, w, l);
        break;
    case WM_ERASEBKGND: {
        RECT r;
        GetClientRect(window, &r);
        FillRect((HDC)w, &r, self->transparent ? GetStockObject(BLACK_BRUSH) : GetSysColorBrush(COLOR_WINDOW)); // a transparent window shows this black as nothing
        return 1;
    }
    case WM_SIZE:
        if (w != SIZE_MINIMIZED) oxy_webview_fit(self);
        return 0;
    case WM_SHOWWINDOW:
        if (self->controller) ICoreWebView2Controller_put_IsVisible(self->controller, w != 0); // a page in the tray draws nothing
        break;
    case WM_MOVE:
        if (self->controller) ICoreWebView2Controller_NotifyParentWindowPositionChanged(self->controller), oxy_webview_views_moved(self);
        return 0;
    case WM_SETFOCUS:
        if (self->controller) ICoreWebView2Controller_MoveFocus(self->controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
        return 0;
    case WM_DPICHANGED: {
        const RECT *r = (const RECT *)l;
        SetWindowPos(window, NULL, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
        return 0;
    }
    case WM_TIMER:
        KillTimer(window, w);
        if (w == OXY_LIMIT) {
            oxy_webview_give_up(self, HRESULT_FROM_WIN32(ERROR_TIMEOUT));
        } else {
            HRESULT hr = oxy_webview_try_browser();
            if (FAILED(hr)) oxy_webview_give_up(self, hr);
        }
        return 0;
    case WM_DESTROY:
        closed(self);
        return 0;
    }
    return DefWindowProcW(window, message, w, l);
}

// Makes a window without a page, still hidden, and adds it to the others.
Window *oxy_webview_create_window(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent) {
    WNDCLASSEXW class = {
        .cbSize = sizeof class,
        .lpfnWndProc = on_message,
        .hInstance = GetModuleHandleW(NULL),
        .hCursor = LoadCursorW(NULL, IDC_ARROW),
        .hIcon = LoadIconW(NULL, IDI_APPLICATION),
        .lpszClassName = L"OxyWebview",
    };
    RegisterClassExW(&class);
    Window *w = calloc(1, sizeof *w);
    if (!w) return NULL;
    w->id = oxy_webview_to_wide(id, id_len), w->script = oxy_webview_to_wide(script, script_len);
    w->title_bar = title_bar, w->transparent = transparent;
    wchar_t *name = oxy_webview_to_wide(title, title_len);
    if (name && w->id && w->script) CreateWindowExW(0, class.lpszClassName, name, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, class.hInstance, w);
    free(name);
    if (!w->window) return free(w->id), free(w->script), free(w), NULL;

    UINT dpi = GetDpiForWindow(w->window);
    RECT r = {0, 0, (LONG)(width * (float)dpi / 96), (LONG)(height * (float)dpi / 96)};
    AdjustWindowRectExForDpi(&r, WS_OVERLAPPEDWINDOW, FALSE, 0, dpi);
    if (!title_bar) r.top = 0;
    SetWindowPos(w->window, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);
    if (app.first) w->next = app.first->next, app.first->next = w; else app.first = w;
    return w;
}
