// Starts WebView2 in the window. It answers through callbacks: first the environment, then the controller.
#include "webview.h"
#include <shellapi.h>
#include <shlobj.h>
#include <stdio.h>

// The app's data can still belong to another browser: one that is closing, which can take a minute after a crash, or the
// one of an open window from an older version of the app, whose `websites` were different. The window waits for two minutes.
#define MOST_TRIES 480
static bool is_taken(HRESULT hr) { return hr == HRESULT_FROM_WIN32(ERROR_BUSY) || hr == HRESULT_FROM_WIN32(ERROR_INVALID_STATE); }

static HRESULT STDMETHODCALLTYPE controller_query(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

// The page may load only once the browser has the scripts, because they bring its rules.
static HRESULT STDMETHODCALLTYPE script_query(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE script_ready(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *self, HRESULT hr, LPCWSTR unused) {
    (void)self, (void)unused;
    if (app.closing) return S_OK;
    if (SUCCEEDED(hr)) hr = ICoreWebView2_Navigate(app.view, app.address);
    return FAILED(hr) ? oxy_webview_give_up(hr) : S_OK;
}

static ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler on_script = {
    &(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandlerVtbl){
        script_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *))keep,
        script_ready,
    }};

static HRESULT STDMETHODCALLTYPE controller_ready(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, HRESULT hr, ICoreWebView2Controller *controller) {
    (void)self;
    if (app.closing) return S_OK;
    if (is_taken(hr) && app.tries++ < MOST_TRIES) return SetTimer(app.window, OXY_TRY_AGAIN, 250, NULL), S_OK;
    oxy_webview_restore_switches();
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
    if (app.test_folder) {
        UINT32 process = 0;
        ICoreWebView2_get_BrowserProcessId(view, &process);
        app.test_browser = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, process);
    }
    if (SUCCEEDED(hr)) hr = oxy_webview_choose_tools(view);
    if (SUCCEEDED(hr)) hr = oxy_webview_start_frame(view);
    if (SUCCEEDED(hr)) hr = oxy_webview_listen(view);
    if (SUCCEEDED(hr)) hr = oxy_webview_start_rules(view);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, app.script, &on_script);
    app.view = view;
    oxy_webview_fit();
    // The window often gets the keyboard before the browser is there, and then nothing would pass it on to the page.
    if (GetFocus() == app.window) ICoreWebView2Controller_MoveFocus(controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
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
    if (FAILED(hr)) return oxy_webview_give_up(hr);
    ICoreWebView2Environment_AddRef(environment);
    if (app.environment) ICoreWebView2Environment_Release(app.environment);
    app.environment = environment;
    hr = ICoreWebView2Environment_CreateCoreWebView2Controller(environment, app.window, &on_controller);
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
// `oxy dev` with a dev server gets a folder of its own, because browsers with different switches cannot share one.
static wchar_t *data_folder(const wchar_t *id) {
    PWSTR base = NULL;
    wchar_t *out = NULL;
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &base))) {
        size_t n = wcslen(base) + wcslen(id) + sizeof "\\\\WebView2-dev";
        out = calloc(n, sizeof *out);
        if (out) swprintf_s(out, n, L"%ls\\%ls\\WebView2%ls", base, id, !app.folder && wcsncmp(app.address, L"http:", 5) == 0 ? L"-dev" : L"");
    }
    CoTaskMemFree(base);
    return out;
}

// `%TEMP%\oxy-test-<process>`. Tests run side by side, and Blood ends every program that a test started. With one folder
// they would share one browser, and lose it when the first test ends.
static wchar_t *test_folder(void) {
    wchar_t temp[MAX_PATH + 1];
    DWORD n = GetTempPathW(MAX_PATH + 1, temp);
    if (n == 0 || n > MAX_PATH) return NULL;
    size_t room = n + 32; // more than the text needs, because deleting takes a text that ends in two zeros
    wchar_t *out = calloc(room, sizeof *out);
    if (out) swprintf_s(out, room - 1, L"%lsoxy-test-%lu", temp, GetCurrentProcessId());
    return out;
}

// Ends the test's own browser, which would stay for some seconds and keep its files open, and deletes its data.
void oxy_webview_end_test(void) {
    if (app.test_browser) {
        TerminateProcess(app.test_browser, 0);
        WaitForSingleObject(app.test_browser, 5000);
        CloseHandle(app.test_browser);
    }
    if (app.test_folder) SHFileOperationW(&(SHFILEOPSTRUCTW){.wFunc = FO_DELETE, .pFrom = app.test_folder, .fFlags = FOF_NO_UI});
    free(app.data);
}

HRESULT oxy_webview_start_browser(const wchar_t *id, bool testing) {
    if (testing) app.test_folder = test_folder();
    app.data = testing ? app.test_folder : data_folder(id);
    oxy_webview_cut_network();
    return oxy_webview_try_browser();
}

// WebView2 remembers a refusal, so every try needs a new environment.
HRESULT oxy_webview_try_browser(void) {
    return app.data ? CreateCoreWebView2EnvironmentWithOptions(NULL, app.data, NULL, &on_environment) : E_OUTOFMEMORY;
}
