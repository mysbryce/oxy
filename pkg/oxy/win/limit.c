// What a person may do with a window: how small it gets, whether it changes its size, and whether it stays in front.
#include <windows.h>
#include <commctrl.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct Limit {
    float width, height; // the smallest inside, in points
    bool resizable, on_top;
} Limit;

static Limit next = {.resizable = true};

// For the window that `oxy_window_place` gets next.
void oxy_window_limit(float width, float height, bool resizable, bool on_top) { next = (Limit){width, height, resizable, on_top}; }

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    Limit *limit = (Limit *)data;
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, on_message, id), free(limit);
    LRESULT result = DefSubclassProc(window, message, w, l);
    if (message == WM_GETMINMAXINFO && !IsIconic(window)) {
        RECT out, in;
        GetWindowRect(window, &out), GetClientRect(window, &in);
        float dots = (float)GetDpiForWindow(window) / 96;
        POINT *least = &((MINMAXINFO *)l)->ptMinTrackSize;
        least->x = max(least->x, (LONG)(limit->width * dots) + out.right - out.left - in.right);
        least->y = max(least->y, (LONG)(limit->height * dots) + out.bottom - out.top - in.bottom);
    }
    return result;
}

void oxy_window_use_limit(HWND window) {
    const UINT only = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
    if (next.width > 0 || next.height > 0) {
        Limit *limit = malloc(sizeof *limit);
        if (limit) *limit = next, SetWindowSubclass(window, on_message, 2, (DWORD_PTR)limit);
    }
    if (!next.resizable) {
        // The edges get thinner, and the inside stays as large as it was.
        RECT before, in, out;
        GetClientRect(window, &before);
        SetWindowLongW(window, GWL_STYLE, GetWindowLongW(window, GWL_STYLE) & ~(WS_THICKFRAME | WS_MAXIMIZEBOX));
        SetWindowPos(window, NULL, 0, 0, 0, 0, only | SWP_NOSIZE | SWP_FRAMECHANGED);
        GetClientRect(window, &in), GetWindowRect(window, &out);
        SetWindowPos(window, NULL, 0, 0, out.right - out.left + before.right - in.right, out.bottom - out.top + before.bottom - in.bottom, only);
    }
    if (next.on_top) SetWindowPos(window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}
