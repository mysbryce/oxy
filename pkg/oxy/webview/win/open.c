// The functions that Blood calls to open and close the windows of an app.
#include "webview.h"
#include <shellapi.h>

App app;

// A built app has no console, so this says why it cannot start. The page is `app:FOLDER` only in a built app.
static void ask_for_runtime(const uint8_t *title, size_t title_len) {
    wchar_t *name = oxy_webview_to_wide(title, title_len);
    int answer = MessageBoxW(NULL, L"This app needs the WebView2 Runtime, a free part of Windows from Microsoft.\n\nDo you want to download it now?", name ? name : L"", MB_YESNO | MB_ICONWARNING);
    if (answer == IDYES) ShellExecuteW(NULL, NULL, L"https://go.microsoft.com/fwlink/p/?LinkId=2124703", NULL, NULL, SW_SHOWNORMAL);
    free(name);
}

// On Windows, `oxy.WindowSys` has done this already.
bool oxy_webview_first(const uint8_t *id, size_t len) { return (void)id, (void)len, true; }

// Opens the app's own window. Always follow with `oxy_webview_close`, also after a failure.
int32_t oxy_webview_open(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *page, size_t page_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent, const uint8_t *sites, size_t sites_len, const uint8_t *policy, size_t policy_len, const uint8_t *view_policy, size_t view_policy_len, bool testing) {
    app.error = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (FAILED(app.error)) return OXY_FAILED;
    app.com = true;
    app.page = oxy_webview_to_wide(page, page_len);
    app.sites = oxy_webview_to_wide(sites, sites_len), app.policy = oxy_webview_to_wide(policy, policy_len), app.view_policy = oxy_webview_to_wide(view_policy, view_policy_len);
    app.error = E_OUTOFMEMORY;
    if (!app.page || !app.sites || !app.policy || !app.view_policy) return OXY_FAILED;

    LPWSTR version = NULL;
    app.error = GetAvailableCoreWebView2BrowserVersionString(NULL, &version);
    CoTaskMemFree(version);
    if (FAILED(app.error)) {
        if (!testing && wcsncmp(app.page, L"app:", 4) == 0) ask_for_runtime(title, title_len);
        return OXY_NO_RUNTIME;
    }
    int32_t found = oxy_webview_find_page(app.page);
    if (found != OXY_OK) return found;

    Window *w = oxy_webview_create_window(id, id_len, title, title_len, script, script_len, width, height, title_bar, transparent);
    if (!w) return app.error = HRESULT_FROM_WIN32(GetLastError()), OXY_FAILED;
    HRESULT hr = oxy_webview_start_browser(w->id, testing);
    if (FAILED(hr)) oxy_webview_give_up(w, hr);
    return OXY_OK;
}

static Window *find_window(const uint8_t *id, size_t len) {
    wchar_t *text = oxy_webview_to_wide(id, len);
    Window *w = text ? app.first : NULL;
    while (w && !(w->window && wcscmp(w->id, text) == 0)) w = w->next;
    free(text);
    return w;
}

// Opens one more window for the same page. False when the window with this id only came to the front.
bool oxy_webview_open_more(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *script, size_t script_len, float width, float height, bool title_bar, bool transparent) {
    Window *w = find_window(id, id_len);
    if (w) return oxy_window_show(w->window), false;
    w = app.first && app.first->window ? oxy_webview_create_window(id, id_len, title, title_len, script, script_len, width, height, title_bar, transparent) : NULL;
    if (w) oxy_webview_start_page(w);
    return w && w->window;
}

void oxy_webview_close_one(const uint8_t *id, size_t len) {
    Window *w = find_window(id, len);
    if (w) DestroyWindow(w->window);
}

// Every window shows its page again, for `oxy dev`.
void oxy_webview_reload(void) {
    for (Window *w = app.first; w; w = w->next) if (w->window && w->view) ICoreWebView2_Reload(w->view);
}

bool oxy_webview_is_open(const uint8_t *id, size_t len) { return find_window(id, len); }

bool oxy_webview_has_more(void) {
    for (Window *w = app.first ? app.first->next : NULL; w; w = w->next) if (w->window) return true;
    return false;
}

// Closes the app after this many seconds, unless this is called again before. For tests.
void oxy_webview_limit(uint32_t seconds) {
    if (app.first && app.first->window) SetTimer(app.first->window, OXY_LIMIT, seconds * 1000, NULL);
}

// Closes every window and frees everything. Returns the Windows error that stopped the app, or 0.
int32_t oxy_webview_close(void) {
    HRESULT error = FAILED(app.error) ? app.error : 0;
    if (app.first && app.first->window) {
        MSG quit;
        DestroyWindow(app.first->window);
        PeekMessageW(&quit, NULL, WM_QUIT, WM_QUIT, PM_REMOVE); // or the app's next window would close at once
    }
    oxy_webview_drop_calls();
    oxy_webview_end_test();
    if (app.site) IUri_Release(app.site);
    for (Window *w = app.first; w; w = w->next) free(w->id), free(w->script), w->id = w->script = NULL;
    free(app.folder), free(app.page), free(app.sites), free(app.policy), free(app.view_policy);
    if (app.com) CoUninitialize();
    app = (App){0};
    return error;
}
