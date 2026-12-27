// Finds the WebView2 runtime on this computer and starts it. Microsoft's own loader does the same, but is a compiled file
// of 11 MB, which nobody can read.
#include "webview.h"
#include <stdio.h>

// Microsoft does not document this function. Its loaders call it too, also the ones inside older apps, so it has to stay.
typedef HRESULT(STDMETHODCALLTYPE *Create)(bool look_for_running, int kind, PCWSTR data, IUnknown *options, ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *done);
static Create create;
#define INSTALLED 0 // the other `kind` is a runtime that an app brings along

// The runtime's installer writes its folder into the registry: for everybody on this computer, or only for this person.
// shortcut: 64-bit Intel and AMD only, add arm64 when Blood can build for Windows on ARM
static HRESULT load(HKEY root) {
    wchar_t folder[MAX_PATH] = L"", file[MAX_PATH + 64];
    DWORD size = sizeof folder;
    LSTATUS failed = RegGetValueW(root, L"SOFTWARE\\Microsoft\\EdgeUpdate\\ClientState\\{F3017226-FE2A-4295-8BDF-00C3A9A7E4C5}", L"EBWebView", RRF_RT_REG_SZ | RRF_SUBKEY_WOW6432KEY, NULL, folder, &size);
    if (failed) return HRESULT_FROM_WIN32(failed);
    if (!folder[0]) return HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
    swprintf_s(file, ARRAYSIZE(file), L"%ls\\EBWebView\\x64\\EmbeddedBrowserWebView.dll", folder);
    HMODULE runtime = LoadLibraryExW(file, NULL, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    if (runtime) create = (Create)(void *)GetProcAddress(runtime, "CreateWebViewEnvironmentWithOptionsInternal");
    return create ? S_OK : HRESULT_FROM_WIN32(GetLastError());
}

// Fails when the runtime is not installed.
HRESULT oxy_webview_find_runtime(void) {
    if (create || SUCCEEDED(load(HKEY_LOCAL_MACHINE))) return S_OK;
    return load(HKEY_CURRENT_USER);
}

// Only after `oxy_webview_find_runtime`.
HRESULT oxy_webview_start_runtime(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *done) {
    return create(true, INSTALLED, app.data, (IUnknown *)&oxy_webview_options, done);
}
