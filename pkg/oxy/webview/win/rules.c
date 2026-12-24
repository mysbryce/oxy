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

static bool may_go(const wchar_t *address) {
    if (!address) return false;
    if (oxy_webview_is_own_site(address)) return true;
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
    (void)self, (void)view;
    LPWSTR address = NULL;
    HRESULT hr = ICoreWebView2NavigationStartingEventArgs_get_Uri(args, &address);
    if (FAILED(hr) || !may_go(address)) hr = ICoreWebView2NavigationStartingEventArgs_put_Cancel(args, TRUE);
    CoTaskMemFree(address);
    return hr;
}
HANDLER(navigation, ICoreWebView2NavigationStartingEventHandler);

// WebView2 sends the request for a new page before `navigation` can cancel it, so the request has to be answered here.
static HRESULT STDMETHODCALLTYPE document(ICoreWebView2WebResourceRequestedEventHandler *self, ICoreWebView2 *view, ICoreWebView2WebResourceRequestedEventArgs *args) {
    (void)self, (void)view;
    ICoreWebView2WebResourceRequest *request = NULL;
    ICoreWebView2WebResourceResponse *refusal = NULL;
    LPWSTR address = NULL;
    HRESULT hr = ICoreWebView2WebResourceRequestedEventArgs_get_Request(args, &request);
    if (SUCCEEDED(hr)) hr = ICoreWebView2WebResourceRequest_get_Uri(request, &address);
    if (FAILED(hr) || !may_go(address)) {
        hr = ICoreWebView2Environment_CreateWebResourceResponse(app.environment, NULL, 403, L"Not in the app's websites", L"", &refusal);
        if (SUCCEEDED(hr)) hr = ICoreWebView2WebResourceRequestedEventArgs_put_Response(args, refusal);
    }
    CoTaskMemFree(address);
    if (request) ICoreWebView2WebResourceRequest_Release(request);
    if (refusal) ICoreWebView2WebResourceResponse_Release(refusal);
    return hr;
}
HANDLER(document, ICoreWebView2WebResourceRequestedEventHandler);

static HRESULT STDMETHODCALLTYPE new_window(ICoreWebView2NewWindowRequestedEventHandler *self, ICoreWebView2 *view, ICoreWebView2NewWindowRequestedEventArgs *args) {
    (void)self, (void)view;
    LPWSTR address = NULL;
    HRESULT hr = ICoreWebView2NewWindowRequestedEventArgs_get_Uri(args, &address);
    if (FAILED(hr) || !may_go(address)) hr = ICoreWebView2NewWindowRequestedEventArgs_put_Handled(args, TRUE);
    CoTaskMemFree(address);
    return hr;
}
HANDLER(new_window, ICoreWebView2NewWindowRequestedEventHandler);

HRESULT oxy_webview_start_rules(ICoreWebView2 *view) {
    EventRegistrationToken token;
    size_t room = wcslen(SCRIPT) + wcslen(app.policy);
    wchar_t *script = calloc(room, sizeof *script);
    if (!script) return E_OUTOFMEMORY;
    swprintf_s(script, room, SCRIPT, app.policy);
    HRESULT hr = ICoreWebView2_AddScriptToExecuteOnDocumentCreated(view, script, NULL);
    free(script);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_AddWebResourceRequestedFilter(view, L"*", COREWEBVIEW2_WEB_RESOURCE_CONTEXT_DOCUMENT);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_WebResourceRequested(view, &on_document, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NavigationStarting(view, &on_navigation, &token);
    if (SUCCEEDED(hr)) hr = ICoreWebView2_add_NewWindowRequested(view, &on_new_window, &token);
    return hr;
}

// An app that lists no website needs no network. Its browser finds no computer but this page's own, so that nothing gets out
// even in ways that a policy does not cover, such as prefetching. WebView2 reads this variable when it starts the browser.
// shortcut: an app with websites has only the policy, because this switch also hides a company's proxy, add the proxy's name to use it there
#define SWITCHES L"WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS"
static wchar_t *old_switches;
static bool cut;

void oxy_webview_cut_network(void) {
    if (wcscmp(app.sites, L" ") != 0) return;
    DWORD n = GetEnvironmentVariableW(SWITCHES, NULL, 0);
    size_t room = n + 400;
    BSTR host = NULL;
    wchar_t *now = calloc(room, sizeof *now);
    old_switches = n ? calloc(n, sizeof *old_switches) : NULL;
    if (old_switches) GetEnvironmentVariableW(SWITCHES, old_switches, n);
    if (!app.folder) IUri_GetHost(app.site, &host);
    if (now) {
        swprintf_s(now, room, L"%ls --host-rules=\"MAP * ~NOTFOUND%ls%.255ls\"", old_switches ? old_switches : L"", host ? L", EXCLUDE " : L"", host ? host : L"");
        cut = SetEnvironmentVariableW(SWITCHES, now);
    }
    SysFreeString(host), free(now);
}

// Other programs that the app starts must not get the switch.
void oxy_webview_restore_switches(void) {
    if (cut) SetEnvironmentVariableW(SWITCHES, old_switches);
    free(old_switches);
    old_switches = NULL, cut = false;
}
