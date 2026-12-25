// Light or dark: what the app asks for, or else what Windows uses. The title bars follow it.
#include <dwmapi.h>
#include <stdint.h>
#include <windows.h>

enum { SYSTEM, LIGHT, DARK }; // see `color.blood`
static uint32_t asked;

// 1 is light, and 2 is dark.
uint32_t oxy_window_colors(void) {
    if (asked != SYSTEM) return asked;
    DWORD light = 1, size = sizeof light;
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &light, &size);
    return light ? LIGHT : DARK;
}

static BOOL CALLBACK color(HWND window, LPARAM dark) {
    BOOL on = (BOOL)dark;
    DwmSetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &on, sizeof on);
    return TRUE;
}

// Gives every window its title bar again: a new window, or after a change in Windows' settings.
void oxy_window_color_frames(void) { EnumThreadWindows(GetCurrentThreadId(), color, oxy_window_colors() == DARK); }

void oxy_window_use_colors(uint32_t scheme) {
    asked = scheme;
    oxy_window_color_frames();
}
