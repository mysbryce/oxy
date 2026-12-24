// Shortcuts on Windows, which sends them to this thread. A hook sees them in both front ends, before their own loops.
#include "../shortcut.h"
#include "desktop.h"

static LRESULT CALLBACK on_message(int code, WPARAM removed, LPARAM l) {
    const MSG *m = (const MSG *)l;
    if (code == HC_ACTION && removed == PM_REMOVE && m->message == WM_HOTKEY && !m->hwnd) {
        Shortcut *s = oxy_desktop_shortcuts;
        while (s && s->id != (int32_t)m->wParam) s = s->next;
        if (s) oxy_desktop_press(s);
    }
    return CallNextHookEx(NULL, code, removed, l);
}

void oxy_desktop_remove_shortcut(uint32_t modifiers, uint32_t key, uint32_t x_key) {
    (void)x_key;
    Shortcut *s = oxy_desktop_find_shortcut(modifiers, key);
    if (!s) return;
    UnregisterHotKey(NULL, s->id);
    oxy_desktop_drop_shortcut(s);
}

// Returns 0, -1 when another program has these keys, or an error code.
int32_t oxy_desktop_add_shortcut(uint32_t modifiers, uint32_t key, uint32_t x_key, const uint8_t *message, size_t len) {
    static HHOOK hook;
    if (!hook) hook = SetWindowsHookExW(WH_GETMESSAGE, on_message, NULL, GetCurrentThreadId());
    if (!hook) return (int32_t)GetLastError();
    oxy_desktop_remove_shortcut(modifiers, key, x_key);
    Shortcut *s = oxy_desktop_keep_shortcut(modifiers, key, message, len);
    if (!s) return ERROR_NOT_ENOUGH_MEMORY;
    if (RegisterHotKey(NULL, s->id, modifiers | MOD_NOREPEAT, key)) return 0;
    int32_t code = (int32_t)GetLastError();
    oxy_desktop_drop_shortcut(s);
    return code == ERROR_HOTKEY_ALREADY_REGISTERED ? -1 : code;
}
