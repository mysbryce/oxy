// Takes the network away from an app that lists no website, with a switch for its browser.
#include "webview.h"
#include <stdio.h>

// An app that lists no website needs no network. Its browser finds no computer but this page's own, so that nothing gets out
// even in ways that a policy does not cover, such as prefetching. The switch goes in through these options, because WebView2
// ignores the variable `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS` in an app that runs as administrator.
// shortcut: an app with websites has only the policy, because this switch also hides a company's proxy, add the proxy's name to use it there
static wchar_t switches[400];

void oxy_webview_cut_network(void) {
    BSTR host = NULL;
    switches[0] = 0;
    if (wcscmp(app.sites, L" ") != 0) return;
    if (!app.folder) IUri_GetHost(app.site, &host);
    swprintf_s(switches, ARRAYSIZE(switches), L"--host-rules=\"MAP * ~NOTFOUND%ls%.255ls\"", host ? L", EXCLUDE " : L"", host ? host : L"");
    SysFreeString(host);
}

static HRESULT STDMETHODCALLTYPE options_query(ICoreWebView2EnvironmentOptions *self, REFIID id, void **out) {
    bool known = IsEqualIID(id, &IID_IUnknown) || IsEqualIID(id, &IID_ICoreWebView2EnvironmentOptions);
    *out = known ? self : NULL;
    return known ? S_OK : E_NOINTERFACE;
}

static HRESULT copy_text(const wchar_t *text, LPWSTR *out) {
    size_t size = (wcslen(text) + 1) * sizeof *text;
    *out = CoTaskMemAlloc(size);
    return *out ? memcpy(*out, text, size), S_OK : E_OUTOFMEMORY;
}

static HRESULT STDMETHODCALLTYPE options_switches(ICoreWebView2EnvironmentOptions *self, LPWSTR *out) { (void)self; return copy_text(switches, out); }
static HRESULT STDMETHODCALLTYPE options_language(ICoreWebView2EnvironmentOptions *self, LPWSTR *out) { (void)self; *out = NULL; return S_OK; }
// The oldest version that Microsoft names for this. WebView2 refuses options without one.
static HRESULT STDMETHODCALLTYPE options_version(ICoreWebView2EnvironmentOptions *self, LPWSTR *out) { (void)self; return copy_text(L"86.0.616.0", out); }
static HRESULT STDMETHODCALLTYPE options_sign_in(ICoreWebView2EnvironmentOptions *self, BOOL *out) { (void)self; *out = FALSE; return S_OK; }
static HRESULT STDMETHODCALLTYPE options_put(ICoreWebView2EnvironmentOptions *self, LPCWSTR text) { (void)self, (void)text; return E_NOTIMPL; }
static HRESULT STDMETHODCALLTYPE options_put_sign_in(ICoreWebView2EnvironmentOptions *self, BOOL allow) { (void)self, (void)allow; return E_NOTIMPL; }

ICoreWebView2EnvironmentOptions oxy_webview_options = {
    &(ICoreWebView2EnvironmentOptionsVtbl){
        options_query,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2EnvironmentOptions *))keep,
        (ULONG(STDMETHODCALLTYPE *)(ICoreWebView2EnvironmentOptions *))keep,
        options_switches, options_put, options_language, options_put, options_version, options_put, options_sign_in, options_put_sign_in,
    }};
