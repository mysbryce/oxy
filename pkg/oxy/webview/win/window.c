// The window, and the functions that Blood calls to open and close it.
#include "webview.h"

App app;

wchar_t *oxy_webview_to_wide(const uint8_t *text, size_t len) {
    int n = len > INT_MAX ? 0 : MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, NULL, 0);
    wchar_t *out = calloc((size_t)n + 1, sizeof *out);
    if (out && n) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, out, n);
    return out;
}

// Closes the window and lets `oxy_webview_close` report `hr`.
HRESULT oxy_webview_give_up(HRESULT hr) {
    app.error = hr;
    DestroyWindow(app.window);
    return hr;
}

void oxy_webview_fit(void) {
    RECT r;
    if (!app.controller || !GetClientRect(app.window, &r)) return;
    ICoreWebView2Controller_put_Bounds(app.controller, r);
    oxy_webview_fit_edge(r.right);
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l) {
    switch (message) {
    case WM_NCCALCSIZE:
        if (!app.title_bar) return oxy_webview_cover_title_bar(window, w, l);
        break;
    case WM_SIZE:
        if (w != SIZE_MINIMIZED) oxy_webview_fit();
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
    case WM_TIMER:
        KillTimer(window, w);
        if (w == OXY_LIMIT) {
            oxy_webview_give_up(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
        } else {
            HRESULT hr = oxy_webview_try_browser();
            if (FAILED(hr)) oxy_webview_give_up(hr);
        }
        return 0;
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
        if (app.environment) {
            ICoreWebView2Environment_Release(app.environment);
            app.environment = NULL;
        }
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, w, l);
}

static int32_t open_window(const wchar_t *id, const wchar_t *title, wchar_t *page, float width, float height, bool testing) {
    LPWSTR version = NULL;
    app.error = GetAvailableCoreWebView2BrowserVersionString(NULL, &version);
    CoTaskMemFree(version);
    if (FAILED(app.error)) return OXY_NO_RUNTIME;
    int32_t found = oxy_webview_find_page(page);
    if (found != OXY_OK) return found;

    WNDCLASSEXW class = {
        .cbSize = sizeof class,
        .lpfnWndProc = on_message,
        .hInstance = GetModuleHandleW(NULL),
        .hCursor = LoadCursorW(NULL, IDC_ARROW),
        .hIcon = LoadIconW(NULL, IDI_APPLICATION),
        .hbrBackground = app.transparent ? GetStockObject(BLACK_BRUSH) : GetSysColorBrush(COLOR_WINDOW), // Windows shows this black as nothing
        .lpszClassName = L"OxyWebview",
    };
    RegisterClassExW(&class);
    app.window = CreateWindowExW(0, class.lpszClassName, title, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, class.hInstance, NULL);
    if (!app.window) return app.error = HRESULT_FROM_WIN32(GetLastError()), OXY_FAILED;

    UINT dpi = GetDpiForWindow(app.window);
    RECT r = {0, 0, (LONG)(width * (float)dpi / 96), (LONG)(height * (float)dpi / 96)};
    AdjustWindowRectExForDpi(&r, WS_OVERLAPPEDWINDOW, FALSE, 0, dpi);
    if (!app.title_bar) r.top = 0;
    SetWindowPos(app.window, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);

    HRESULT hr = oxy_webview_start_browser(id, testing);
    if (FAILED(hr)) oxy_webview_give_up(hr);
    return OXY_OK;
}

// On Windows, `oxy.WindowSys` has done this already.
bool oxy_webview_first(const uint8_t *id, size_t len) { return (void)id, (void)len, true; }

// Shows the window. Always follow with `oxy_webview_close`, also after a failure.
int32_t oxy_webview_open(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent, const uint8_t *sites, size_t sites_len, const uint8_t *policy, size_t policy_len, bool testing) {
    app.title_bar = title_bar, app.transparent = transparent;
    app.error = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(app.error)) return OXY_FAILED;
    app.com = true;
    app.page = oxy_webview_to_wide(page, page_len);
    app.script = oxy_webview_to_wide(script, script_len);
    app.sites = oxy_webview_to_wide(sites, sites_len), app.policy = oxy_webview_to_wide(policy, policy_len);
    wchar_t *wide_id = oxy_webview_to_wide(id, id_len), *wide_title = oxy_webview_to_wide(title, title_len);
    app.error = E_OUTOFMEMORY;
    int32_t result = wide_id && wide_title && app.page && app.script && app.sites && app.policy ? open_window(wide_id, wide_title, app.page, width, height, testing) : OXY_FAILED;
    free(wide_id), free(wide_title);
    return result;
}

// Closes the window after this many seconds, unless this is called again before. For tests.
void oxy_webview_limit(uint32_t seconds) {
    if (app.window) SetTimer(app.window, OXY_LIMIT, seconds * 1000, NULL);
}

// Frees everything. Returns the Windows error that stopped the window, or 0.
int32_t oxy_webview_close(void) {
    HRESULT error = FAILED(app.error) ? app.error : 0;
    oxy_webview_drop_calls();
    oxy_webview_restore_switches();
    oxy_webview_end_test();
    if (app.site) IUri_Release(app.site);
    free(app.folder), free(app.page), free(app.script), free(app.sites), free(app.policy);
    if (app.com) CoUninitialize();
    app = (App){0};
    return error;
}
