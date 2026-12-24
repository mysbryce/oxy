// A native window without the system's title bar, or a transparent one. `pkg/ui` made the window, and this changes it.
#include <windows.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <stdbool.h>
#include <stdint.h>

// shortcut: one window per program, and 64 areas, make both grow when Oxy opens several windows
typedef struct Area {
    float x, y, width, height;
    bool moves;
} Area;

static HWND window;
static WNDPROC before;
static Area areas[64];
static uint32_t count;

static int border(void) {
    UINT dpi = GetDpiForWindow(window);
    return GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
}

static LRESULT part_at(LPARAM l) {
    POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    RECT r;
    ScreenToClient(window, &p);
    GetClientRect(window, &r);
    if (!IsZoomed(window) && p.y < border() / 2) return p.x < border() ? HTTOPLEFT : p.x >= r.right - border() ? HTTOPRIGHT : HTTOP;
    float scale = (float)GetDpiForWindow(window) / 96, x = (float)p.x / scale, y = (float)p.y / scale;
    LRESULT part = HTCLIENT;
    for (uint32_t i = 0; i < count; i++) {
        const Area *a = &areas[i];
        if (x >= a->x && x < a->x + a->width && y >= a->y && y < a->y + a->height) part = a->moves ? HTCAPTION : HTCLIENT;
    }
    return part;
}

static LRESULT CALLBACK on_message(HWND w, UINT message, WPARAM wide, LPARAM l) {
    if (message == WM_NCCALCSIZE) {
        // The other edges, the shadow and snapping stay as Windows makes them.
        // shortcut: a taskbar that hides itself stays hidden behind a maximized window, leave it one pixel when someone needs it
        RECT *area = (RECT *)l; // also the first field of NCCALCSIZE_PARAMS
        LONG top = area->top;
        LRESULT result = DefWindowProcW(w, message, wide, l);
        area->top = top + (IsZoomed(w) ? border() : 0);
        return result;
    }
    LRESULT result = CallWindowProcW(before, w, message, wide, l);
    return message == WM_NCHITTEST && result == HTCLIENT ? part_at(l) : result;
}

static BOOL CALLBACK is_ours(HWND w, LPARAM found) {
    wchar_t name[32];
    if (!GetClassNameW(w, name, ARRAYSIZE(name)) || wcscmp(name, L"BloodUiWindowClass")) return TRUE;
    *(HWND *)found = w;
    return FALSE;
}

// Changes this thread's window. Without a title bar, what was below it keeps its size. Returns 0, or a Windows error.
int32_t oxy_native_change_frame(bool title_bar, bool transparent) {
    window = NULL, count = 0;
    EnumThreadWindows(GetCurrentThreadId(), is_ours, (LPARAM)&window);
    if (!window) return ERROR_INVALID_WINDOW_HANDLE;
    if (transparent) {
        // `pkg/ui` draws nothing behind the app, but asks Windows 11 to fill that with a color of its own.
        // Older versions of Windows do not know this setting, and do not need it.
        DwmSetWindowAttribute(window, DWMWA_SYSTEMBACKDROP_TYPE, &(int){DWMSBT_NONE}, sizeof(int));
    }
    if (title_bar) return 0;

    RECT whole, old, new;
    GetWindowRect(window, &whole), GetClientRect(window, &old);
    before = (WNDPROC)SetWindowLongPtrW(window, GWLP_WNDPROC, (LONG_PTR)on_message);
    if (!before) return (int32_t)GetLastError();
    const UINT keep = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
    SetWindowPos(window, NULL, 0, 0, 0, 0, keep | SWP_NOSIZE | SWP_FRAMECHANGED);
    GetClientRect(window, &new);
    SetWindowPos(window, NULL, 0, 0, whole.right - whole.left, whole.bottom - whole.top - (new.bottom - old.bottom), keep);
    return 0;
}

// Replaces the areas that move the window, one at a time. A later area is in front of the earlier ones.
void oxy_native_set_area(uint32_t index, float x, float y, float width, float height, bool moves) {
    if (index < ARRAYSIZE(areas)) areas[index] = (Area){x, y, width, height, moves};
}

void oxy_native_set_area_count(uint32_t n) {
    count = min(n, ARRAYSIZE(areas));
}

// Ten milliseconds, for a test that waits for the window.
void oxy_native_pause(void) { Sleep(10); }

// Windows sends everything through the one loop that `pkg/ui` runs.
bool oxy_native_share_turn(void) { return false; }
