// Starts WebView2 in a window. It answers through callbacks: first the environment, then the controller.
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
    (void)unused;
    Window *w = OWNER(self, on_script);
    if (!w->view) return S_OK;
    if (SUCCEEDED(hr)) hr = ICoreWebView2_Navigate(w->view, app.address);
    return FAILED(hr) ? oxy_webview_give_up(w, hr) : S_OK;
}

static ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandlerVtbl on_script = {
    script_query,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *))keep,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler *))keep,
    script_ready,
};

static HRESULT STDMETHODCALLTYPE load_query(ICoreWebView2ContentLoadingEventHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2ContentLoadingEventHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

// A page that loads again knows nothing of the views that the page before has opened.
static HRESULT STDMETHODCALLTYPE page_loads(ICoreWebView2ContentLoadingEventHandler *self, ICoreWebView2 *view, ICoreWebView2ContentLoadingEventArgs *args) {
    (void)view, (void)args;
    Window *w = OWNER(self, on_load);
    if (w->loaded) oxy_webview_close_views(w);
    w->loaded = true;
    return S_OK;
}

static ICoreWebView2ContentLoadingEventHandlerVtbl on_load = {
    load_query,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2ContentLoadingEventHandler *))keep,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2ContentLoadingEventHandler *))keep,
    page_loads,
};

// What the page gets for `prefers-color-scheme`. 0 follows Windows. WebView2 has the same numbers as `color.blood`, and
// can keep the last one in the app's data, so that every start says it again.
static uint32_t scheme;
static void color_page(Window *w) {
    ICoreWebView2_13 *view = NULL;
    ICoreWebView2Profile *profile = NULL;
    if (!w->view || FAILED(ICoreWebView2_QueryInterface(w->view, &IID_ICoreWebView2_13, (void **)&view))) return;
    if (SUCCEEDED(ICoreWebView2_13_get_Profile(view, &profile))) {
        ICoreWebView2Profile_put_PreferredColorScheme(profile, (COREWEBVIEW2_PREFERRED_COLOR_SCHEME)scheme);
        ICoreWebView2Profile_Release(profile);
    }
    ICoreWebView2_13_Release(view);
}

void oxy_webview_use_colors(uint32_t asked) {
    scheme = asked;
    for (Window *w = app.first; w; w = w->next) color_page(w);
}

static float zoom = 1;
void oxy_webview_zoom(float asked) {
    zoom = asked;
    for (Window *w = app.first; w; w = w->next) if (w->controller) ICoreWebView2Controller_put_ZoomFactor(w->controller, zoom), oxy_webview_fit_views(w);
}

// Gives the page its rules and its script, and then loads it.
static HRESULT open_page(Window *w) {
    HRESULT hr = ICoreWebView2Controller_get_CoreWebView2(w->controller, &w->view);
    if (FAILED(hr)) return hr;
    if (app.folder) {
        ICoreWebView2_3 *view3 = NULL;
        hr = ICoreWebView2_QueryInterface(w->view, &IID_ICoreWebView2_3, (void **)&view3);
        if (FAILED(hr)) return hr;
        // Other websites may not read the app's files.
        hr = ICoreWebView2_3_SetVirtualHostNameToFolderMapping(view3, L"app.localhost", app.folder, COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY_CORS);
        ICoreWebView2_3_Release(view3);
    }
    if (app.test_folder && !app.test_browser) {
        UINT32 process = 0;
        ICoreWebView2_get_BrowserProcessId(w->view, &process);
        app.test_browser = OpenProcess(PROCESS_TERMINATE | SYNCHRONIZE, FALSE, process);
    }
    color_page(w);
    if (zoom != 1) ICoreWebView2Controller_put_ZoomFactor(w->controller, zoom);
    if (SUCCEEDED(hr)) hr = oxy_webview_choose_tools(w->view);
    if (SUCCEEDED(hr)) hr = oxy_webview_start_frame(w);
    if (SUCCEEDED(hr)) hr = oxy_webview_listen(w);
    if (SUCCEEDED(hr)) hr = oxy_webview_start_rules(w->view, app.policy);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_ContentLoading(w->view, &w->on_load, &(EventRegistrationToken){0});
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(w->view, w->script, &w->on_script);
    return hr;
}

static HRESULT STDMETHODCALLTYPE controller_ready(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *self, HRESULT hr, ICoreWebView2Controller *controller) {
    Window *w = OWNER(self, on_controller);
    if (!w->window) return controller ? ICoreWebView2Controller_Close(controller) : S_OK; // the person was faster
    if (w == app.first && is_taken(hr) && app.tries++ < MOST_TRIES) return SetTimer(w->window, OXY_TRY_AGAIN, 250, NULL), S_OK;
    if (FAILED(hr)) return oxy_webview_give_up(w, hr);
    ICoreWebView2Controller_AddRef(controller);
    w->controller = controller;
    oxy_webview_fit(w);
    hr = open_page(w);
    if (FAILED(hr)) return oxy_webview_give_up(w, hr);
    oxy_webview_fit(w);
    // The window often gets the keyboard before the browser is there, and then nothing would pass it on to the page.
    if (GetFocus() == w->window) ICoreWebView2Controller_MoveFocus(controller, COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
    if (w == app.first) {
        app.ready = true;
        for (Window *other = w->next; other; other = other->next) oxy_webview_start_page(other);
    }
    return S_OK;
}

static ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl on_controller = {
    controller_query,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *))keep,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *))keep,
    controller_ready,
};

static void ask_controller(Window *w) {
    w->on_controller.lpVtbl = &on_controller, w->on_script.lpVtbl = &on_script, w->on_load.lpVtbl = &on_load;
    HRESULT hr = ICoreWebView2Environment_CreateCoreWebView2Controller(app.environment, w->window, &w->on_controller);
    if (FAILED(hr)) oxy_webview_give_up(w, hr);
}

// For every window but the first. One that opens before the browser is ready gets its page then.
void oxy_webview_start_page(Window *w) {
    if (app.ready && w->window) ask_controller(w);
}

static HRESULT STDMETHODCALLTYPE environment_query(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE environment_ready(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *self, HRESULT hr, ICoreWebView2Environment *environment) {
    (void)self;
    if (!app.first || !app.first->window) return S_OK;
    if (FAILED(hr)) return oxy_webview_give_up(app.first, hr);
    ICoreWebView2Environment_AddRef(environment);
    if (app.environment) ICoreWebView2Environment_Release(app.environment);
    app.environment = environment;
    ask_controller(app.first);
    return S_OK;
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
    return app.data ? CreateCoreWebView2EnvironmentWithOptions(NULL, app.data, &oxy_webview_options, &on_environment) : E_OUTOFMEMORY;
}
