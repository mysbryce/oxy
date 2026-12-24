// Calls from the page to Blood, and the answers. Only the app's own site may call.
//
// Calls wait in a queue that Blood empties with `oxy_webview_next`. C never calls Blood, so apps have no
// callbacks to approve. Run `tests/windows.ps1` after any change: it attacks this file.
#include "webview.h"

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

HRESULT oxy_webview_listen(ICoreWebView2 *view) {
    EventRegistrationToken token;
    return ICoreWebView2_add_WebMessageReceived(view, &on_page_message, &token);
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
        wchar_t *text = oxy_webview_to_wide(json, len);
        if (text) ICoreWebView2_PostWebMessageAsJson(app.view, text);
        free(text);
    }
    CoTaskMemFree(source);
}
