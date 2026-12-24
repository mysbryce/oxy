// The Windows webview window. The COM calls live here because a Blood package that apps depend on
// may not make them itself. Everything runs on the thread that calls `oxy_webview_run`.
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "WebView2.h"

// Keep these in step with `webview.blood`.
enum { OXY_OK = 0, OXY_NO_RUNTIME = 1, OXY_NO_PAGE = 2, OXY_FAILED = 3 };

// shortcut: one webview window per program, make this a per-window allocation when Oxy opens several
static struct {
    HWND window;
    ICoreWebView2Controller *controller;
    wchar_t *folder; // NULL when `address` is a web address
    wchar_t *address;
    HRESULT error;
    bool closing; // WebView2 can still call back while the window closes, with an "aborted" error
} app;

static wchar_t *to_wide(const uint8_t *text, size_t len) {
    int n = len > INT_MAX ? 0 : MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, NULL, 0);
    wchar_t *out = calloc((size_t)n + 1, sizeof *out);
    if (out && n) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, out, n);
    return out;
}

// Closes the window and lets `oxy_webview_run` report `hr`.
static HRESULT give_up(HRESULT hr) {
    app.error = hr;
    DestroyWindow(app.window);
    return hr;
}

static void fit(void) {
    RECT r;
    if (app.controller && GetClientRect(app.window, &r)) ICoreWebView2Controller_put_Bounds(app.controller, r);
}

// Both callbacks below are static objects, so counting references would do nothing.
static ULONG STDMETHODCALLTYPE keep(void *self) { (void)self; return 1; }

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
    if (SUCCEEDED(hr)) hr = ICoreWebView2_Navigate(view, app.address);
    ICoreWebView2_Release(view);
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

// Sets `app.folder` and `app.address`. Returns false when the folder has no `index.html`.
static bool find_page(wchar_t *page) {
    if (wcsncmp(page, L"http://", 7) == 0 || wcsncmp(page, L"https://", 8) == 0) {
        app.address = page;
        return true;
    }
    DWORD n = GetFullPathNameW(page, 0, NULL, NULL);
    app.folder = calloc((size_t)n + sizeof "\\index.html", sizeof *app.folder);
    if (!n || !app.folder || !GetFullPathNameW(page, n, app.folder, NULL)) return false;
    size_t end = wcslen(app.folder);
    wcscpy_s(app.folder + end, sizeof "\\index.html", L"\\index.html");
    DWORD found = GetFileAttributesW(app.folder);
    app.folder[end] = 0;
    app.address = L"https://app.localhost/index.html";
    return found != INVALID_FILE_ATTRIBUTES && !(found & FILE_ATTRIBUTE_DIRECTORY);
}

static int32_t run(const wchar_t *id, const wchar_t *title, wchar_t *page, float width, float height, int32_t *code) {
    LPWSTR version = NULL;
    HRESULT hr = GetAvailableCoreWebView2BrowserVersionString(NULL, &version);
    CoTaskMemFree(version);
    if (FAILED(hr)) return *code = hr, OXY_NO_RUNTIME;
    if (!find_page(page)) return OXY_NO_PAGE;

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
    if (!app.window) return *code = HRESULT_FROM_WIN32(GetLastError()), OXY_FAILED;

    UINT dpi = GetDpiForWindow(app.window);
    RECT r = {0, 0, (LONG)(width * (float)dpi / 96), (LONG)(height * (float)dpi / 96)};
    AdjustWindowRectExForDpi(&r, WS_OVERLAPPEDWINDOW, FALSE, 0, dpi);
    SetWindowPos(app.window, NULL, 0, 0, r.right - r.left, r.bottom - r.top, SWP_NOMOVE | SWP_NOZORDER);
    ShowWindow(app.window, SW_SHOWDEFAULT);

    wchar_t *data = data_folder(id);
    hr = data ? CreateCoreWebView2EnvironmentWithOptions(NULL, data, NULL, &on_environment) : E_OUTOFMEMORY;
    if (FAILED(hr)) give_up(hr);
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    free(data);
    *code = app.error;
    return FAILED(app.error) ? OXY_FAILED : OXY_OK;
}

// Shows the window and returns after it closes. `code` receives the Windows error, if there is one.
int32_t oxy_webview_run(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, float width, float height, int32_t *code) {
    *code = 0;
    if (app.window) return OXY_FAILED;
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(com)) return *code = com, OXY_FAILED;
    wchar_t *wide_id = to_wide(id, id_len), *wide_title = to_wide(title, title_len), *wide_page = to_wide(page, page_len);
    int32_t result = wide_id && wide_title && wide_page ? run(wide_id, wide_title, wide_page, width, height, code) : OXY_FAILED;
    free(app.folder);
    free(wide_id), free(wide_title), free(wide_page);
    app = (typeof(app)){0};
    CoUninitialize();
    return result;
}
