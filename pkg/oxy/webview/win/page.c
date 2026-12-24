// Finds what the window shows: a folder of files or a web address.
#include "webview.h"

// `app:web` is the folder `web` next to the program: a built app finds its page wherever it is started from.
static wchar_t *beside_program(const wchar_t *name) {
    wchar_t program[MAX_PATH * 4];
    DWORD n = GetModuleFileNameW(NULL, program, MAX_PATH * 4);
    wchar_t *slash = n && n < MAX_PATH * 4 ? wcsrchr(program, L'\\') : NULL;
    if (!slash || !*name || wcspbrk(name, L"\\/:") || wcscmp(name, L"..") == 0) return NULL;
    slash[1] = 0;
    size_t size = wcslen(program) + wcslen(name) + 1;
    wchar_t *out = calloc(size, sizeof *out);
    if (out) wcscpy_s(out, size, program), wcscat_s(out, size, name);
    return out;
}

// People can look into a page with F12 while they make the app, but not in the app that `oxy build` made.
HRESULT oxy_webview_choose_tools(ICoreWebView2 *view) {
    ICoreWebView2Settings *settings = NULL;
    HRESULT hr = ICoreWebView2_get_Settings(view, &settings);
    if (FAILED(hr)) return hr;
    hr = ICoreWebView2Settings_put_AreDevToolsEnabled(settings, !app.built);
    ICoreWebView2Settings_Release(settings);
    return hr;
}

// Sets `app.folder`, `app.address` and `app.site`.
int32_t oxy_webview_find_page(wchar_t *page) {
    if (wcsncmp(page, L"http://", 7) == 0 || wcsncmp(page, L"https://", 8) == 0) {
        app.address = page;
    } else {
        wchar_t *beside = NULL;
        if (wcsncmp(page, L"app:", 4) == 0) {
            app.built = true;
            beside = beside_program(page + 4);
            if (!beside) return OXY_NO_PAGE;
            page = beside;
        }
        DWORD n = GetFullPathNameW(page, 0, NULL, NULL);
        app.folder = calloc((size_t)n + sizeof "\\index.html", sizeof *app.folder);
        bool full = n && app.folder && GetFullPathNameW(page, n, app.folder, NULL);
        free(beside);
        if (!full) return OXY_NO_PAGE;
        size_t end = wcslen(app.folder);
        wcscpy_s(app.folder + end, sizeof "\\index.html", L"\\index.html");
        DWORD found = GetFileAttributesW(app.folder);
        app.folder[end] = 0;
        if (found == INVALID_FILE_ATTRIBUTES || found & FILE_ATTRIBUTE_DIRECTORY) return OXY_NO_PAGE;
        app.address = L"https://app.localhost/index.html";
    }
    BSTR host = NULL;
    if (FAILED(CreateUri(app.address, Uri_CREATE_CANONICALIZE, 0, &app.site)) || IUri_GetHost(app.site, &host) != S_OK) return OXY_NO_PAGE;
    // Anyone on the network can change a plain http page, and this page may call the app's functions.
    bool local = wcscmp(host, L"localhost") == 0 || wcscmp(host, L"127.0.0.1") == 0 || wcscmp(host, L"::1") == 0 || wcscmp(host, L"[::1]") == 0;
    SysFreeString(host);
    return local || wcsncmp(app.address, L"https://", 8) == 0 ? OXY_OK : OXY_UNSAFE_PAGE;
}
