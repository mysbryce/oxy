// A native window without the system's title bar, or a transparent one. `pkg/ui` made the window, and this changes it.
// It also takes clicks with the right mouse button, which `pkg/ui` does not pass on.
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <windowsx.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct Area {
    float x, y, width, height;
    bool moves;
} Area;

// One window, with the number that Blood gave it.
// shortcut: 64 areas, make them grow when a title bar needs more
typedef struct Frame {
    struct Frame *next;
    uint64_t number;
    HWND window;
    bool title_bar, transparent;
    Area areas[64];
    uint32_t count;
    int64_t clicked; // where the right button was let go, or -1
} Frame;

static Frame *frames;

// In the package `oxy`: the window that has just opened.
HWND oxy_window_newest(void);
void oxy_window_show(HWND window);

static Frame *find(uint64_t number) {
    Frame *f = frames;
    while (f && f->number != number) f = f->next;
    return f;
}

// `pkg/ui` draws nothing behind the app, but asks Windows for a background there: Windows 11 fills it with a color of its
// own, and each version draws the window's frame below everything. `pkg/ui` asks again when the computer's colors change.
static void clear_background(HWND window) {
    DwmSetWindowAttribute(window, DWMWA_SYSTEMBACKDROP_TYPE, &(int){DWMSBT_NONE}, sizeof(int)); // unknown before Windows 11
    DwmExtendFrameIntoClientArea(window, &(MARGINS){0});
}

static int border(HWND window) {
    UINT dpi = GetDpiForWindow(window);
    return GetSystemMetricsForDpi(SM_CYSIZEFRAME, dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, dpi);
}

static LRESULT part_at(const Frame *f, LPARAM l) {
    POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
    RECT r;
    ScreenToClient(f->window, &p);
    GetClientRect(f->window, &r);
    const int edge = border(f->window);
    if (!IsZoomed(f->window) && GetWindowLongW(f->window, GWL_STYLE) & WS_THICKFRAME && p.y < edge / 2) return p.x < edge ? HTTOPLEFT : p.x >= r.right - edge ? HTTOPRIGHT : HTTOP;
    float scale = (float)GetDpiForWindow(f->window) / 96, x = (float)p.x / scale, y = (float)p.y / scale;
    LRESULT part = HTCLIENT;
    for (uint32_t i = 0; i < f->count; i++) {
        const Area *a = &f->areas[i];
        if (x >= a->x && x < a->x + a->width && y >= a->y && y < a->y + a->height) part = a->moves ? HTCAPTION : HTCLIENT;
    }
    return part;
}

static LRESULT CALLBACK on_message(HWND w, UINT message, WPARAM wide, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    Frame *f = (Frame *)data;
    if (message == WM_NCDESTROY) {
        Frame **at = &frames;
        while (*at != f) at = &(*at)->next;
        *at = f->next;
        RemoveWindowSubclass(w, on_message, id);
        free(f);
        return DefSubclassProc(w, message, wide, l);
    }
    if (message == WM_NCCALCSIZE && !f->title_bar) {
        // The other edges, the shadow and snapping stay as Windows makes them.
        // shortcut: a taskbar that hides itself stays hidden behind a maximized window, leave it one pixel when someone needs it
        RECT *area = (RECT *)l; // also the first field of NCCALCSIZE_PARAMS
        LONG top = area->top;
        LRESULT result = DefWindowProcW(w, message, wide, l);
        area->top = top + (IsZoomed(w) ? border(w) : 0);
        return result;
    }
    if (message == WM_RBUTTONUP) {
        const UINT dpi = GetDpiForWindow(w);
        const int64_t x = MulDiv(GET_X_LPARAM(l), 96, dpi), y = MulDiv(GET_Y_LPARAM(l), 96, dpi);
        if (x >= 0 && y >= 0) f->clicked = x * 65536 + y;
        message = WM_MOUSEMOVE, wide = 0; // `pkg/ui` takes this one, so its loop turns and asks for the click
    }
    LRESULT result = DefSubclassProc(w, message, wide, l);
    if (message == WM_SETTINGCHANGE && f->transparent) clear_background(w);
    return message == WM_NCHITTEST && result == HTCLIENT && !f->title_bar ? part_at(f, l) : result;
}

// Changes the newest window. Without a title bar, what was below it keeps its size. Returns 0, or a Windows error.
int32_t oxy_native_change_frame(uint64_t number, bool title_bar, bool transparent) {
    HWND window = oxy_window_newest();
    // With this argument, `ui` draws into a file and opens no window. The pictures of the website are made so.
    if (!window) return wcsstr(GetCommandLineW(), L"--headless-render ") ? 0 : ERROR_INVALID_WINDOW_HANDLE;
    Frame *f = calloc(1, sizeof *f);
    if (!f) return ERROR_NOT_ENOUGH_MEMORY;
    f->next = frames, f->number = number, f->window = window, f->title_bar = title_bar, f->transparent = transparent, f->clicked = -1;
    if (!SetWindowSubclass(window, on_message, 2, (DWORD_PTR)f)) return free(f), ERROR_INVALID_WINDOW_HANDLE;
    frames = f;
    if (transparent) clear_background(window);
    if (title_bar) return 0;

    RECT whole, old, new;
    GetWindowRect(window, &whole), GetClientRect(window, &old);
    const UINT keep = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
    SetWindowPos(window, NULL, 0, 0, 0, 0, keep | SWP_NOSIZE | SWP_FRAMECHANGED);
    GetClientRect(window, &new);
    SetWindowPos(window, NULL, 0, 0, whole.right - whole.left, whole.bottom - whole.top - (new.bottom - old.bottom), keep);
    return 0;
}

// Replaces the areas that move the window, one at a time. A later area is in front of the earlier ones.
void oxy_native_set_area(uint64_t number, uint32_t index, float x, float y, float width, float height, bool moves) {
    Frame *f = find(number);
    if (f && index < ARRAYSIZE(f->areas)) f->areas[index] = (Area){x, y, width, height, moves};
}

void oxy_native_set_area_count(uint64_t number, uint32_t n) {
    Frame *f = find(number);
    if (f) f->count = min(n, ARRAYSIZE(f->areas));
}

// Where somebody has clicked with the right button since the last question: x * 65536 + y in points, or -1.
int64_t oxy_native_right_click(uint64_t number) {
    Frame *f = find(number);
    const int64_t at = f ? f->clicked : -1;
    if (f) f->clicked = -1;
    return at;
}

// Brings the window to the front.
void oxy_native_show(uint64_t number) {
    Frame *f = find(number);
    if (f) oxy_window_show(f->window);
}

// Ten milliseconds, for a test that waits for the window.
void oxy_native_pause(void) { Sleep(10); }

// Windows sends everything through the one loop that `pkg/ui` runs.
bool oxy_native_share_turn(void) { return false; }
