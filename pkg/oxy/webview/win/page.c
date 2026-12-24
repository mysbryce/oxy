// Finds what the window shows: a folder of files or a web address.
#include "webview.h"

// Sets `app.folder`, `app.address` and `app.site`.
int32_t oxy_webview_find_page(wchar_t *page) {
    if (wcsncmp(page, L"http://", 7) == 0 || wcsncmp(page, L"https://", 8) == 0) {
        app.address = page;
    } else {
        DWORD n = GetFullPathNameW(page, 0, NULL, NULL);
        app.folder = calloc((size_t)n + sizeof "\\index.html", sizeof *app.folder);
        if (!n || !app.folder || !GetFullPathNameW(page, n, app.folder, NULL)) return OXY_NO_PAGE;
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
