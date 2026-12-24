// Text on the clipboard.
#include "../answer.h"
#include "desktop.h"

// Another program can hold the clipboard for a moment.
static bool open_clipboard(void) {
    for (int tries = 0; tries < 20; tries++) {
        if (OpenClipboard(oxy_desktop_window())) return true;
        Sleep(10);
    }
    return false;
}

// Returns 0 or an error code.
int32_t oxy_desktop_write_clipboard(const uint8_t *text, size_t len) {
    wchar_t *wide = oxy_desktop_to_wide(text, len);
    if (!wide) return ERROR_NOT_ENOUGH_MEMORY;
    size_t size = (wcslen(wide) + 1) * sizeof *wide;
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, size);
    void *to = memory ? GlobalLock(memory) : NULL;
    if (to) memcpy(to, wide, size), GlobalUnlock(memory);
    free(wide);
    if (!to) return ERROR_NOT_ENOUGH_MEMORY;
    if (!open_clipboard()) return GlobalFree(memory), ERROR_BUSY;
    int32_t code = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory) ? 0 : (int32_t)GetLastError();
    CloseClipboard();
    if (code) GlobalFree(memory); // after success it belongs to Windows
    return code;
}

// The length of the text, 0 when the clipboard has none, or -1 when it does not open.
int64_t oxy_desktop_read_clipboard(void) {
    if (!open_clipboard()) return -1;
    HGLOBAL memory = GetClipboardData(CF_UNICODETEXT);
    const wchar_t *wide = memory ? GlobalLock(memory) : NULL;
    char *text = wide ? oxy_desktop_to_utf8(wide) : NULL;
    if (wide) GlobalUnlock(memory);
    CloseClipboard();
    return text ? oxy_desktop_keep(text) : 0;
}
