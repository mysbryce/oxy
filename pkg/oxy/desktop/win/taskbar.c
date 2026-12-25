// Progress and a number on the app's button in the taskbar: https://learn.microsoft.com/windows/win32/shell/taskbar-extensions
#define COBJMACROS
#include "desktop.h"
#include <commctrl.h>
#include <shobjidl.h>
#include <stdio.h>

static HWND owner; // the app's own window, as for the menu bar
static uint32_t state, number;
static double part;
static UINT is_new; // the message for a new button

// A red circle with the number in it. The caller destroys it.
static HICON draw(const wchar_t *text) {
    int size = GetSystemMetricsForDpi(SM_CXSMICON, GetDpiForWindow(owner));
    BITMAPINFO about = {.bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = size, .biHeight = -size, .biPlanes = 1, .biBitCount = 32}};
    uint8_t *dots = NULL;
    HDC to = CreateCompatibleDC(NULL);
    HBITMAP color = CreateDIBSection(to, &about, DIB_RGB_COLORS, (void **)&dots, NULL, 0), mask = CreateBitmap(size, size, 1, 1, NULL);
    HFONT font = CreateFontW(-size * (wcslen(text) > 1 ? 10 : 12) / 16, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
    HICON icon = NULL;
    if (color && mask && font) {
        // First white text on black. How white a dot is says how much of the letter it has.
        HGDIOBJ old = SelectObject(to, color), old_font = SelectObject(to, font);
        SetTextColor(to, RGB(255, 255, 255)), SetBkMode(to, TRANSPARENT);
        DrawTextW(to, text, -1, &(RECT){0, 0, size, size}, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
        GdiFlush();
        for (int y = 0; y < size; y++) for (int x = 0; x < size; x++) {
            uint8_t *dot = dots + (y * size + x) * 4, white = dot[1];
            int inside = 0; // of 16 places in this dot
            for (int i = 0; i < 16; i++) {
                double right = x + (i % 4 + 0.5) / 4 - size / 2.0, down = y + (i / 4 + 0.5) / 4 - size / 2.0;
                inside += right * right + down * down <= size * size / 4.0;
            }
            static const uint8_t red[] = {0x31, 0x2B, 0xC4}; // blue, green, red
            for (int c = 0; c < 3; c++) dot[c] = (uint8_t)(red[c] + (255 - red[c]) * white / 255);
            dot[3] = (uint8_t)(inside * 255 / 16);
        }
        SelectObject(to, old), SelectObject(to, old_font);
        icon = CreateIconIndirect(&(ICONINFO){.fIcon = TRUE, .hbmMask = mask, .hbmColor = color});
    }
    if (font) DeleteObject(font);
    if (color) DeleteObject(color);
    if (mask) DeleteObject(mask);
    DeleteDC(to);
    return icon;
}

static void show(void) {
    static const TBPFLAG states[] = {TBPF_NOPROGRESS, TBPF_INDETERMINATE, TBPF_NORMAL, TBPF_ERROR}; // see `taskbar.blood`
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    ITaskbarList3 *bar = NULL;
    if (SUCCEEDED(CoCreateInstance(&CLSID_TaskbarList, NULL, CLSCTX_INPROC_SERVER, &IID_ITaskbarList3, (void **)&bar))) {
        if (SUCCEEDED(ITaskbarList3_HrInit(bar))) {
            ITaskbarList3_SetProgressState(bar, owner, states[state]);
            if (state > 1) ITaskbarList3_SetProgressValue(bar, owner, (ULONGLONG)(part * 1000), 1000);
            wchar_t all[16], text[4];
            swprintf(all, 16, L"%u", number), swprintf(text, 4, L"%u", number > 99 ? 99 : number); // three digits do not fit
            HICON icon = number ? draw(text) : NULL;
            ITaskbarList3_SetOverlayIcon(bar, owner, icon, number ? all : NULL); // the text is for a screen reader
            if (icon) DestroyIcon(icon);
        }
        ITaskbarList3_Release(bar);
    }
    if (SUCCEEDED(com)) CoUninitialize();
}

// Windows forgets both when the button is new: after the window was hidden, or after the taskbar has started again.
static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    (void)id, (void)data;
    if (message == is_new) show();
    return DefSubclassProc(window, message, w, l);
}

static void change(void) {
    if (!IsWindow(owner)) {
        if (!(owner = oxy_desktop_own_window())) return;
        is_new = RegisterWindowMessageW(L"TaskbarButtonCreated");
        ChangeWindowMessageFilterEx(owner, is_new, MSGFLT_ALLOW, NULL); // Windows keeps it from an app that runs as administrator
        SetWindowSubclass(owner, on_message, 1, 0);
    }
    show();
}

void oxy_desktop_set_progress(const uint8_t *id, size_t id_len, uint32_t kind, double how_far) {
    (void)id, (void)id_len;
    state = kind, part = how_far;
    change();
}

void oxy_desktop_set_badge(const uint8_t *id, size_t id_len, uint32_t count) {
    (void)id, (void)id_len;
    number = count;
    change();
}
