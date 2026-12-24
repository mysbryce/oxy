// File dialogs.
#include "desktop.h"
#include <shobjidl.h>

static BOOL CALLBACK first_visible(HWND window, LPARAM found) {
    if (!IsWindowVisible(window)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

// The app's window. The dialog must belong to it, so that the person cannot use the app until they answer.
static HWND owner(void) {
    HWND window = GetActiveWindow();
    if (!window) EnumThreadWindows(GetCurrentThreadId(), first_visible, (LPARAM)&window);
    return window;
}

// `txt;md` becomes `*.txt;*.md`.
static wchar_t *patterns(const wchar_t *extensions) {
    size_t count = 1;
    for (const wchar_t *c = extensions; *c; c++) count += *c == L';';
    wchar_t *out = calloc(wcslen(extensions) + count * 2 + 1, sizeof *out), *to = out;
    if (!out) return NULL;
    *to++ = L'*', *to++ = L'.';
    for (const wchar_t *c = extensions; *c; c++) {
        *to++ = *c;
        if (*c == L';') *to++ = L'*', *to++ = L'.';
    }
    return out;
}

static HRESULT ask(IFileDialog *dialog, int32_t kind, const wchar_t *title, const wchar_t *name, const wchar_t *extensions, char **path) {
    FILEOPENDIALOGOPTIONS options = 0;
    HRESULT hr = IFileDialog_GetOptions(dialog, &options);
    // The app wants a path, so leave out places that have none, and do not change the program's current folder.
    if (SUCCEEDED(hr)) hr = IFileDialog_SetOptions(dialog, options | FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | (kind == OXY_OPEN_FOLDER ? FOS_PICKFOLDERS : 0));
    if (SUCCEEDED(hr) && *title) hr = IFileDialog_SetTitle(dialog, title);
    if (SUCCEEDED(hr) && *name) hr = IFileDialog_SetFileName(dialog, name);
    if (SUCCEEDED(hr) && *extensions && kind != OXY_OPEN_FOLDER) {
        wchar_t *shown = patterns(extensions);
        COMDLG_FILTERSPEC filter = {shown, shown};
        hr = shown ? IFileDialog_SetFileTypes(dialog, 1, &filter) : E_OUTOFMEMORY;
        if (SUCCEEDED(hr)) hr = IFileDialog_SetDefaultExtension(dialog, extensions); // it reads up to the first `;`
        free(shown);
    }
    if (SUCCEEDED(hr)) hr = IFileDialog_Show(dialog, owner());
    IShellItem *item = NULL;
    if (SUCCEEDED(hr)) hr = IFileDialog_GetResult(dialog, &item);
    if (FAILED(hr)) return hr;
    PWSTR wide = NULL;
    hr = IShellItem_GetDisplayName(item, SIGDN_FILESYSPATH, &wide);
    if (SUCCEEDED(hr) && !(*path = oxy_desktop_to_utf8(wide))) hr = HRESULT_FROM_WIN32(ERROR_NO_UNICODE_TRANSLATION);
    CoTaskMemFree(wide);
    IShellItem_Release(item);
    return hr;
}

// Returns the length of the path, 0 when the person cancels, or a Windows error, which is below 0.
int64_t oxy_desktop_choose(int32_t kind, const uint8_t *title, size_t title_len, const uint8_t *name, size_t name_len, const uint8_t *extensions, size_t extensions_len) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    wchar_t *texts[] = {oxy_desktop_to_wide(title, title_len), oxy_desktop_to_wide(name, name_len), oxy_desktop_to_wide(extensions, extensions_len)};
    IFileDialog *dialog = NULL;
    char *path = NULL;
    HRESULT hr = texts[0] && texts[1] && texts[2] ? S_OK : E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) hr = CoCreateInstance(kind == OXY_SAVE_FILE ? &CLSID_FileSaveDialog : &CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileDialog, (void **)&dialog);
    if (SUCCEEDED(hr)) hr = ask(dialog, kind, texts[0], texts[1], texts[2], &path);
    if (dialog) IFileDialog_Release(dialog);
    for (int i = 0; i < 3; i++) free(texts[i]);
    if (SUCCEEDED(com)) CoUninitialize();
    if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED)) return 0;
    return FAILED(hr) ? hr : oxy_desktop_keep(path);
}
