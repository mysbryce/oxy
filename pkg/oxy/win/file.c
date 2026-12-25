// Files dropped on a window that has no page in it, and files that Windows opens with the app.
#include "../file.h"
#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <stdlib.h>

enum { LONGEST = 32768 }; // what Windows allows

static char *utf8(const wchar_t *text) {
    int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL);
    char *out = n > 0 ? malloc((size_t)n) : NULL;
    if (out) WideCharToMultiByte(CP_UTF8, 0, text, -1, out, n, NULL, NULL);
    return out;
}

char *oxy_window_file_argument(int which, bool *more) {
    int n = 0;
    LPWSTR *all = CommandLineToArgvW(GetCommandLineW(), &n);
    wchar_t *path = malloc(LONGEST * sizeof *path);
    char *out = NULL;
    *more = all && which < n;
    if (*more && path) {
        DWORD len = GetFullPathNameW(all[which], LONGEST, path, NULL);
        if (len > 0 && len < LONGEST && GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) out = utf8(path);
    }
    free(path), LocalFree(all);
    return out;
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR unused) {
    (void)unused;
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, on_message, id);
    if (message != WM_DROPFILES) return DefSubclassProc(window, message, w, l);
    HDROP drop = (HDROP)w;
    for (UINT i = 0, n = DragQueryFileW(drop, 0xFFFFFFFF, NULL, 0); i < n; i++) {
        UINT len = DragQueryFileW(drop, i, NULL, 0) + 1;
        wchar_t *path = malloc(len * sizeof *path);
        char *text = path && DragQueryFileW(drop, i, path, len) ? utf8(path) : NULL;
        oxy_window_add_file(text);
        free(text), free(path);
    }
    DragFinish(drop);
    return 0;
}

void oxy_window_use_drops(HWND window) {
    if (!oxy_window_has_files()) return;
    DragAcceptFiles(window, TRUE);
    SetWindowSubclass(window, on_message, 3, 0);
}
