// Calls from the page to Blood, and the answers. Only the app's own site may call.
// Run `tests/windows.ps1` after any change: it attacks this file.
#include "webview.h"

// True when `address` has the same scheme, host and port as the app's own page.
bool oxy_webview_is_own_site(const wchar_t *address) {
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

static HRESULT STDMETHODCALLTYPE message_query(ICoreWebView2WebMessageReceivedEventHandler *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2WebMessageReceivedEventHandler);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT STDMETHODCALLTYPE message_received(ICoreWebView2WebMessageReceivedEventHandler *self, ICoreWebView2 *view, ICoreWebView2WebMessageReceivedEventArgs *args) {
    (void)view;
    LPWSTR source = NULL, text = NULL;
    // Another website shown in this window must not reach the app's functions.
    if (SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs_get_Source(args, &source)) && oxy_webview_is_own_site(source)
        && SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs_TryGetWebMessageAsString(args, &text))) {
        bool files = !wcscmp(text, L"oxy.files"); // see `script.blood`
        if (files) oxy_webview_take_files(args);
        int n = files ? 0 : WideCharToMultiByte(CP_UTF8, 0, text, (int)wcslen(text), NULL, 0, NULL, NULL);
        char *room = n > 0 ? oxy_webview_add_call(OWNER(self, on_call), (size_t)n) : NULL;
        if (room) WideCharToMultiByte(CP_UTF8, 0, text, (int)wcslen(text), room, n, NULL, NULL);
    }
    CoTaskMemFree(source);
    CoTaskMemFree(text);
    return S_OK;
}

static ICoreWebView2WebMessageReceivedEventHandlerVtbl on_message = {
    message_query,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2WebMessageReceivedEventHandler *))keep,
    (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2WebMessageReceivedEventHandler *))keep,
    message_received,
};

HRESULT oxy_webview_listen(Window *w) {
    EventRegistrationToken token;
    w->on_call.lpVtbl = &on_message;
    return ICoreWebView2_add_WebMessageReceived(w->view, &w->on_call, &token);
}

// Waits for the next call from a page. Returns its length in bytes, or -1 once the app's own window has closed.
int64_t oxy_webview_next(void) {
    MSG m;
    oxy_webview_caller = NULL;
    while (!oxy_webview_first_call) {
        if (oxy_window_has_change()) return -3;
        // The window goes first, so that it still works when an app keeps sending itself messages.
        if (oxy_window_has_message()) {
            if (!PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) return -2;
            if (m.message == WM_QUIT) return -1;
        } else if (GetMessageW(&m, NULL, 0, 0) <= 0) {
            return -1;
        }
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return (int64_t)oxy_webview_first_call->len;
}

// Sends JSON to the page of a window, unless the window has closed or moved to another website since the call.
static void send(Window *w, const wchar_t *json) {
    LPWSTR source = NULL;
    if (!w || !w->view || !json) return;
    if (SUCCEEDED(ICoreWebView2_get_Source(w->view, &source)) && oxy_webview_is_own_site(source)) ICoreWebView2_PostWebMessageAsJson(w->view, json);
    CoTaskMemFree(source);
}

// Answers the call that Blood took last.
void oxy_webview_reply(const uint8_t *json, size_t len) {
    wchar_t *text = oxy_webview_to_wide(json, len);
    send(oxy_webview_caller, text);
    free(text);
}

// Sends JSON to every page, or to every page except the one that `oxy_webview_reply` answers.
void oxy_webview_tell(const uint8_t *json, size_t len, bool all) {
    wchar_t *text = oxy_webview_to_wide(json, len);
    for (Window *w = app.first; w; w = w->next) if (all || w != oxy_webview_caller) send(w, text);
    free(text);
}
