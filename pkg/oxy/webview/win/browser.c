// Starts WebView2 in the window. It answers through callbacks: first the environment, then the controller.
#include "webview.h"
#include <shlobj.h>
#include <stdio.h>

static HRESULT STDMETHODCALLTYPE controller_query(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE controller_ready(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, HRESULT hr, ICoreWebView2Controller *controller) {
    (void)self;
    if (app.closing) return S_OK;
    if (FAILED(hr)) return oxy_webview_give_up(hr);
    ICoreWebView2Controller_AddRef(controller);
    app.controller = controller;
    oxy_webview_fit();

    ICoreWebView2 *view = NULL;
    hr = ICoreWebView2Controller_get_CoreWebView2(controller, &view);
    if (FAILED(hr)) return oxy_webview_give_up(hr);
    if (app.folder) {
        ICoreWebView2_3 *view3 = NULL;
        hr = ICoreWebView2_QueryInterface(view, &IID_ICoreWebView2_3, (void **)&view3);
        if (SUCCEEDED(hr)) {
            // Other websites may not read the app's files.
            hr = ICoreWebView2_3_SetVirtualHostNameToFolderMapping(view3, L"app.localhost", app.folder, COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY_CORS);
            ICoreWebView2_3_Release(view3);
        }
    }
    if (SUCCEEDED(hr)) hr = oxy_webview_start_frame(view);
    if (SUCCEEDED(hr)) hr = oxy_webview_listen(view);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, app.script, NULL);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_Navigate(view, app.address);
    app.view = view;
    oxy_webview_fit();
    return FAILED(hr) ? oxy_webview_give_up(hr) : S_OK;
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
    return FAILED(hr) ? oxy_webview_give_up(hr) : S_OK;
}

static ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler on_environment = {
    &(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl){
        environment_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *))keep,
        environment_ready,
    }};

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

HRESULT oxy_webview_start_browser(const wchar_t *id) {
    wchar_t *data = data_folder(id);
    HRESULT hr = data ? CreateCoreWebView2EnvironmentWithOptions(NULL, data, NULL, &on_environment) : E_OUTOFMEMORY;
    free(data);
    return hr;
}
