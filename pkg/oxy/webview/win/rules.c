// What the page may load, and where it may go: the app's own site, and the websites that the app lists.
// Run `tests/windows.ps1` after any change: it attacks this file.
#include "webview.h"
#include <stdio.h>

// Gives a document its policy before any other code runs. The browser reads a policy when its element enters the document,
// and keeps it after the element has gone. WebRTC does not follow any policy, so it has to go.
static const wchar_t SCRIPT[] =
    L"(() => {\n"
    L"  const root = document.createElement('html'), head = document.createElement('head'), rule = document.createElement('meta');\n"
    L"  rule.httpEquiv = 'Content-Security-Policy';\n"
    L"  rule.content = `%ls`;\n"
    L"  root.append(head);\n"
    L"  if (document.documentElement) document.documentElement.append(head); else document.append(root);\n"
    L"  head.append(rule);\n"
    L"  head.remove(), root.remove();\n"
    L"  delete window.RTCPeerConnection, delete window.webkitRTCPeerConnection;\n"
    L"})()\n";

// Whether the address belongs to one of the app's `websites`.
bool oxy_webview_is_listed(const wchar_t *address) {
    IUri *uri = NULL;
    BSTR scheme = NULL, host = NULL;
    DWORD port = 0;
    bool listed = false;
    if (SUCCEEDED(CreateUri(address, Uri_CREATE_CANONICALIZE, 0, &uri)) && IUri_GetSchemeName(uri, &scheme) == S_OK && IUri_GetHost(uri, &host) == S_OK
        && IUri_GetPort(uri, &port) == S_OK) {
        // `app.sites` has a space around each website, and leaves out the port that everyone expects.
        wchar_t site[320];
        bool usual = port == (wcscmp(scheme, L"https") == 0 ? 443 : 80);
        int n = usual ? _snwprintf_s(site, 320, _TRUNCATE, L" %ls://%ls ", scheme, host) : _snwprintf_s(site, 320, _TRUNCATE, L" %ls://%ls:%lu ", scheme, host, port);
        listed = n > 0 && wcsstr(app.sites, site);
    }
    SysFreeString(scheme), SysFreeString(host);
    if (uri) IUri_Release(uri);
    return listed;
}

// Only a window's own page may go to the app's files. The website in a `View` may not.
static bool may_go(const ICoreWebView2 *view, const wchar_t *address) {
    const Window *w = app.first;
    while (w && w->view != view) w = w->next;
    return address && ((w && oxy_webview_is_own_site(address)) || oxy_webview_is_listed(address));
}

#define HANDLER(function, type) \
    static HRESULT STDMETHODCALLTYPE function##_query(type *self, REFIID id, void **out) { \
        bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_##type); \
        *out = known ? self : NULL; \
        return known ? S_OK : E_NOINTERFACE; \
    } \
    static type on_##function = { \
        &(type##Vtbl){function##_query, (ULONG(STDMETHODCALLTYPE *)(type *))keep, (ULONG(STDMETHODCALLTYPE *)(type *))keep, function}}

// Keeps the app's page in the window when it, or a frame in it, wants to go to another website.
static HRESULT STDMETHODCALLTYPE navigation(ICoreWebView2NavigationStartingEventHandler *self, ICoreWebView2 *view, ICoreWebView2NavigationStartingEventArgs *args) {
    (void)self;
    LPWSTR address = NULL;
    HRESULT hr = ICoreWebView2NavigationStartingEventArgs_get_Uri(args, &address);
    if (FAILED(hr) || !may_go(view, address)) hr = ICoreWebView2NavigationStartingEventArgs_put_Cancel(args, TRUE);
    CoTaskMemFree(address);
    return hr;
}
HANDLER(navigation, ICoreWebView2NavigationStartingEventHandler);

// WebView2 sends the request for a new page before `navigation` can cancel it, so the request has to be answered here.
static HRESULT STDMETHODCALLTYPE document(ICoreWebView2WebResourceRequestedEventHandler *self, ICoreWebView2 *view, ICoreWebView2WebResourceRequestedEventArgs *args) {
    (void)self;
    ICoreWebView2WebResourceRequest *request = NULL;
    ICoreWebView2WebResourceResponse *refusal = NULL;
    LPWSTR address = NULL;
    HRESULT hr = ICoreWebView2WebResourceRequestedEventArgs_get_Request(args, &request);
    if (SUCCEEDED(hr)) hr = ICoreWebView2WebResourceRequest_get_Uri(request, &address);
    if (FAILED(hr) || !may_go(view, address)) {
        hr = ICoreWebView2Environment_CreateWebResourceResponse(app.environment, NULL, 403, L"Not in the app's websites", L"", &refusal);
        if (SUCCEEDED(hr)) hr = ICoreWebView2WebResourceRequestedEventArgs_put_Response(args, refusal);
    }
    CoTaskMemFree(address);
    if (request) ICoreWebView2WebResourceRequest_Release(request);
    if (refusal) ICoreWebView2WebResourceResponse_Release(refusal);
    return hr;
}
HANDLER(document, ICoreWebView2WebResourceRequestedEventHandler);

// WebView2 would open a window without any of our rules, and the page could then send it anywhere. WebKitGTK opens none either.
static HRESULT STDMETHODCALLTYPE new_window(ICoreWebView2NewWindowRequestedEventHandler *self, ICoreWebView2 *view, ICoreWebView2NewWindowRequestedEventArgs *args) {
    (void)self, (void)view;
    return ICoreWebView2NewWindowRequestedEventArgs_put_Handled(args, TRUE);
}
HANDLER(new_window, ICoreWebView2NewWindowRequestedEventHandler);

HRESULT oxy_webview_start_rules(ICoreWebView2 *view, const wchar_t *policy) {
    EventRegistrationToken token;
    size_t room = wcslen(SCRIPT) + wcslen(policy);
    wchar_t *script = calloc(room, sizeof *script);
    if (!script) return E_OUTOFMEMORY;
    swprintf_s(script, room, SCRIPT, policy);
    HRESULT hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, script, NULL);
    free(script);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddWebResourceRequestedFilter(view, L"*", COREWEBVIEW2_WEB_RESOURCE_CONTEXT_DOCUMENT);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_WebResourceRequested(view, &on_document, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NavigationStarting(view, &on_navigation, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NewWindowRequested(view, &on_new_window, &token);
    return hr;
}
