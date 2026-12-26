// What a window does without any setup, in both front ends: opening the app again shows the window that is open already,
// and the window comes back where it was.
#include "../link.h"
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// The size that the app asked for is kept too, so that a new size in the app's code wins over an old place.
typedef struct Place {
    WINDOWPLACEMENT at;
    float width, height;
} Place;

// What a window remembers until it closes.
typedef struct Memory {
    float width, height;
    bool to_tray; // `close_to_tray`
    wchar_t file[MAX_PATH * 3]; // empty when it does not save its place
} Memory;

void oxy_window_color_frames(void); // in `color.c`
void oxy_window_wake(void);
void oxy_window_use_limit(HWND window); // in `limit.c`
void oxy_window_use_drops(HWND window); // in `file.c`
void oxy_window_forward(HWND open); // in `link.c`
void oxy_window_maximized(bool now); // in `maximize.c`

static wchar_t name[MAX_PATH]; // of the mutex that says the app is open, and of the mark on its window
static wchar_t folder[MAX_PATH * 2];
static HANDLE mine;
static const wchar_t PLACED[] = L"oxy-placed"; // the mark on every window that `oxy_window_place` has seen
static const wchar_t OWN[] = L"oxy-own"; // the mark on the app's own window, which its button in the taskbar belongs to. `oxy.desktop` looks for it
static const wchar_t IN_TRAY[] = L"oxy-in-tray"; // the mark on a window that closing has only hidden. `tray.c` in `oxy.desktop` looks for it

static void take_id(const uint8_t *id, size_t len) {
    wchar_t wide[MAX_PATH] = {0};
    PWSTR base = NULL;
    MultiByteToWideChar(CP_UTF8, 0, (const char *)id, (int)min(len, 200), wide, MAX_PATH - 1);
    swprintf_s(name, ARRAYSIZE(name), L"Local\\oxy-%ls", wide);
    folder[0] = 0;
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &base)) && wcslen(base) < MAX_PATH) {
        swprintf_s(folder, ARRAYSIZE(folder), L"%ls\\%ls", base, wide);
    }
    CoTaskMemFree(base);
}

static BOOL CALLBACK is_marked(HWND window, LPARAM found) {
    if (!GetPropW(window, name)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

// Brings a window to the front, also from the tray. It can be the window of another start of this app, so it does not wait.
void oxy_window_show(HWND window) {
    if (GetPropW(window, IN_TRAY)) ShowWindowAsync(window, SW_SHOW);
    if (IsIconic(window)) ShowWindowAsync(window, SW_RESTORE);
    SetForegroundWindow(window);
}

// False when the app is open already. Then its window comes to the front. Under `oxy dev` every start opens a window,
// because the open one can be an older version.
bool oxy_window_first(const uint8_t *id, size_t len) {
    if (mine || GetEnvironmentVariableW(L"OXY_DEV", NULL, 0)) return true;
    take_id(id, len);
    // The other one can still be opening its window, or be about to end.
    for (int tries = 0; tries < 100; tries++) {
        HANDLE mutex = CreateMutexW(NULL, FALSE, name); // Windows frees it when the program ends
        if (!mutex) return true;
        if (GetLastError() != ERROR_ALREADY_EXISTS) return mine = mutex, true;
        CloseHandle(mutex);
        HWND open = NULL;
        EnumWindows(is_marked, (LPARAM)&open);
        if (open) {
            oxy_window_forward(open);
            oxy_window_show(open);
            return false;
        }
        Sleep(100);
    }
    return true;
}

static BOOL CALLBACK has_icon(HWND window, LPARAM found) { return !(*(bool *)found = GetPropW(window, L"oxy-tray-icon")); }

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR data) {
    Memory *memory = (Memory *)data;
    if (message == WM_ENDSESSION && w) memory->to_tray = false; // Windows, or an installer, ends the app
    if (message == WM_SETTINGCHANGE && l && !wcscmp((const wchar_t *)l, L"ImmersiveColorSet")) oxy_window_color_frames(), oxy_window_wake();
    if (message == WM_SHOWWINDOW && w) RemovePropW(window, IN_TRAY);
    if (message == WM_SIZE && (w == SIZE_MAXIMIZED || w == SIZE_RESTORED) && GetPropW(window, OWN)) oxy_window_maximized(w == SIZE_MAXIMIZED);
    if (message == WM_CLOSE && memory->to_tray) {
        bool icon = false;
        EnumThreadWindows(GetCurrentThreadId(), has_icon, (LPARAM)&icon);
        if (icon) return SetPropW(window, IN_TRAY, window), ShowWindow(window, SW_HIDE), 0;
    }
    if (message == WM_DESTROY || (message == WM_ENDSESSION && w)) {
        Place now = {.at = {.length = sizeof now.at}, .width = memory->width, .height = memory->height};
        if (memory->file[0] && GetWindowPlacement(window, &now.at)) {
            SHCreateDirectoryExW(NULL, folder, NULL);
            WritePrivateProfileStructW(L"window", L"place", &now, sizeof now, memory->file);
        }
        RemovePropW(window, name), RemovePropW(window, PLACED), RemovePropW(window, OWN), RemovePropW(window, IN_TRAY);
    }
    if (message == WM_NCDESTROY) RemoveWindowSubclass(window, on_message, id), free(memory);
    return DefSubclassProc(window, message, w, l);
}

static BOOL CALLBACK is_new(HWND window, LPARAM found) {
    wchar_t class[32];
    if (!GetClassNameW(window, class, ARRAYSIZE(class)) || (wcscmp(class, L"OxyWebview") && wcscmp(class, L"BloodUiWindowClass"))) return TRUE;
    if (GetPropW(window, PLACED)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

// This thread's window that `oxy_window_place` has not seen yet. A front end opens one at a time.
HWND oxy_window_newest(void) {
    HWND window = NULL;
    EnumThreadWindows(GetCurrentThreadId(), is_new, (LPARAM)&window);
    return window;
}

// Shows the picture that `oxy build` has put into the program. Without one, the window keeps its icon.
static void use_icon(HWND window) {
    const int sizes[][3] = {{ICON_BIG, SM_CXICON, SM_CYICON}, {ICON_SMALL, SM_CXSMICON, SM_CYSMICON}};
    for (int i = 0; i < 2; i++) {
        HANDLE icon = LoadImageW(GetModuleHandleW(NULL), MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(sizes[i][1]), GetSystemMetrics(sizes[i][2]), LR_SHARED);
        if (icon) SendMessageW(window, WM_SETICON, sizes[i][0], (LPARAM)icon);
    }
}

// Puts the newest window where it was when it last closed. Windows moves it when that place is on no screen now.
void oxy_window_place(const uint8_t *app, size_t app_len, const uint8_t *which, size_t which_len, float width, float height, bool show, bool remember, bool tray) {
    HWND window = oxy_window_newest();
    Memory *memory = window ? calloc(1, sizeof *memory) : NULL;
    if (!memory) return;
    SetPropW(window, PLACED, window);
    if (!which_len) SetPropW(window, OWN, window);
    use_icon(window);
    memory->width = width, memory->height = height, memory->to_tray = tray;
    Place old = {0};
    if (remember) {
        take_id(app, app_len);
        if (!which_len) SetPropW(window, name, window);
        if (folder[0]) swprintf_s(memory->file, ARRAYSIZE(memory->file), L"%ls\\window%ls%.*hs.ini", folder, which_len ? L"-" : L"", (int)min(which_len, 200), (const char *)which);
        if (!folder[0] || !GetPrivateProfileStructW(L"window", L"place", &old, sizeof old, memory->file) || old.width != width || old.height != height) old = (Place){0};
    }
    SetWindowSubclass(window, on_message, 1, (DWORD_PTR)memory);
    oxy_window_color_frames();
    oxy_window_use_limit(window);
    oxy_window_use_drops(window);
    if (old.at.length == sizeof old.at) {
        bool large = old.at.showCmd == SW_SHOWMAXIMIZED || (old.at.showCmd == SW_SHOWMINIMIZED && old.at.flags & WPF_RESTORETOMAXIMIZED);
        old.at.flags = 0;
        if (!(GetWindowLongW(window, GWL_STYLE) & WS_THICKFRAME)) {
            // The old size can be from a version of the app that let people change it, and now they could not change it back.
            WINDOWPLACEMENT now = {.length = sizeof now};
            GetWindowPlacement(window, &now);
            old.at.rcNormalPosition.right = old.at.rcNormalPosition.left + now.rcNormalPosition.right - now.rcNormalPosition.left;
            old.at.rcNormalPosition.bottom = old.at.rcNormalPosition.top + now.rcNormalPosition.bottom - now.rcNormalPosition.top;
            large = false;
        }
        old.at.showCmd = large ? SW_SHOWMAXIMIZED : show ? SW_SHOWNORMAL : SW_HIDE;
        SetWindowPlacement(window, &old.at);
    } else if (show) {
        ShowWindow(window, SW_SHOWDEFAULT);
    }
}
