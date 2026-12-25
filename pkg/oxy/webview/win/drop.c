// Files that somebody drops on the page. The page sends them on without their paths, which only the browser knows.
#include "webview.h"

void oxy_window_add_file(const char *path); // in the package `oxy`

void oxy_webview_take_files(ICoreWebView2WebMessageReceivedEventArgs *args) {
    ICoreWebView2WebMessageReceivedEventArgs2 *more = NULL;
    ICoreWebView2ObjectCollectionView *all = NULL;
    UINT32 n = 0;
    if (SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs_QueryInterface(args, &IID_ICoreWebView2WebMessageReceivedEventArgs2, (void **)&more))
        && SUCCEEDED(ICoreWebView2WebMessageReceivedEventArgs2_get_AdditionalObjects(more, &all)) && all) ICoreWebView2ObjectCollectionView_get_Count(all, &n);
    for (UINT32 i = 0; i < n; i++) {
        IUnknown *one = NULL;
        ICoreWebView2File *file = NULL;
        LPWSTR path = NULL;
        // A file that the page has made itself has no path.
        if (SUCCEEDED(ICoreWebView2ObjectCollectionView_GetValueAtIndex(all, i, &one)) && one
            && SUCCEEDED(IUnknown_QueryInterface(one, &IID_ICoreWebView2File, (void **)&file)) && SUCCEEDED(ICoreWebView2File_get_Path(file, &path)) && path) {
            int len = WideCharToMultiByte(CP_UTF8, 0, path, -1, NULL, 0, NULL, NULL);
            char *text = len > 0 ? malloc((size_t)len) : NULL;
            if (text && WideCharToMultiByte(CP_UTF8, 0, path, -1, text, len, NULL, NULL)) oxy_window_add_file(text);
            free(text);
        }
        CoTaskMemFree(path);
        if (file) ICoreWebView2File_Release(file);
        if (one) IUnknown_Release(one);
    }
    if (all) ICoreWebView2ObjectCollectionView_Release(all);
    if (more) ICoreWebView2WebMessageReceivedEventArgs2_Release(more);
}
