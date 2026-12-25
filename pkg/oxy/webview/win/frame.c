// The window's frame: an app can hide the system's title bar, and show what is behind the window.
#include "webview.h"
#include <dwmapi.h>

static int border(HWND window) {
    UINT dpi = GetDpiForWindow(window);
    return GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
}

// WM_NCCALCSIZE without a title bar. The other edges, the shadow and snapping stay as Windows makes them.
// shortcut: a taskbar that hides itself stays hidden behind a maximized window, leave it one pixel when someone needs it
LRESULT oxy_webview_cover_title_bar(HWND window, WPARAM w, LPARAM l) {
    RECT *area = (RECT *)l; // also the first field of NCCALCSIZE_PARAMS
    LONG top = area->top;
    LRESULT result = DefWindowProcW(window, WM_NCCALCSIZE, w, l);
    area->top = top + (IsZoomed(window) ? border(window) : 0);
    return result;
}

// The page covers the top edge, where the person resizes the window. So `edge` catches the mouse there.
static LRESULT CALLBACK on_edge(HWND window, UINT message, WPARAM w, LPARAM l) {
    switch (message) {
    case WM_NCHITTEST: {
        RECT r;
        GetWindowRect(window, &r);
        int x = (short)LOWORD(l), corner = border(window) * 2;
        return x < r.left + corner ? HTTOPLEFT : x >= r.right - corner ? HTTOPRIGHT : HTTOP;
    }
    case WM_NCLBUTTONDOWN:
        return SendMessageW(GetParent(window), message, w, l);
    }
    return DefWindowProcW(window, message, w, l);
}

void oxy_webview_fit_edge(Window *w, int width) {
    bool resizes = !IsZoomed(w->window) && GetWindowLongW(w->window, GWL_STYLE) & WS_THICKFRAME;
    if (w->edge) SetWindowPos(w->edge, HWND_TOP, 0, 0, width, border(w->window) / 2, SWP_NOACTIVATE | (resizes ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
}

HRESULT oxy_webview_start_frame(Window *w) {
    HRESULT hr = S_OK;
    if (w->transparent) {
        // Windows shows what is behind the window only after this call. The empty region means no blur.
        HRGN none = CreateRectRgn(0, 0, -1, -1);
        DwmEnableBlurBehindWindow(w->window, &(DWM_BLURBEHIND){.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION, .fEnable = TRUE, .hRgnBlur = none});
        DeleteObject(none);
        ICoreWebView2Controller2 *controller = NULL;
        hr = ICoreWebView2Controller_QueryInterface(w->controller, &IID_ICoreWebView2Controller2, (void **)&controller);
        if (FAILED(hr)) return hr;
        hr = ICoreWebView2Controller2_put_DefaultBackgroundColor(controller, (COREWEBVIEW2_COLOR){0});
        ICoreWebView2Controller2_Release(controller);
    }
    if (FAILED(hr) || w->title_bar) return hr;

    // Lets the page mark the part that moves the window, with `app-region: drag`.
    ICoreWebView2Settings *settings = NULL;
    ICoreWebView2Settings9 *settings9 = NULL;
    hr = ICoreWebView2_get_Settings(w->view, &settings);
    if (FAILED(hr)) return hr;
    hr = ICoreWebView2Settings_QueryInterface(settings, &IID_ICoreWebView2Settings9, (void **)&settings9);
    ICoreWebView2Settings_Release(settings);
    if (FAILED(hr)) return hr;
    hr = ICoreWebView2Settings9_put_IsNonClientRegionSupportEnabled(settings9, TRUE);
    ICoreWebView2Settings9_Release(settings9);

    WNDCLASSEXW class = {.cbSize = sizeof class, .lpfnWndProc = on_edge, .hInstance = GetModuleHandleW(NULL), .lpszClassName = L"OxyWebviewEdge"};
    RegisterClassExW(&class);
    w->edge = CreateWindowExW(WS_EX_LAYERED, class.lpszClassName, NULL, WS_CHILD, 0, 0, 0, 0, w->window, NULL, class.hInstance, NULL);
    // Nobody sees 1 of 255, and at 0 the mouse would go through. Without this window, only resizing at the top is missing.
    if (w->edge) SetLayeredWindowAttributes(w->edge, 0, 1, LWA_ALPHA);
    return S_OK;
}
