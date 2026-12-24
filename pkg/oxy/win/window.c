// What a window does without any setup, in both front ends: opening the app again shows the window that is open already,
// and the window comes back where it was.
#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stdint.h>
#include <stdio.h>

// The size that the app asked for is kept too, so that a new size in the app's code wins over an old place.
typedef struct Place {
    WINDOWPLACEMENT at;
    float width, height;
} Place;

// shortcut: one window per program, keep these for each window when Oxy opens several
static wchar_t name[MAX_PATH]; // of the mutex that says the app is open, and of the mark on its window
static wchar_t folder[MAX_PATH * 2], file[MAX_PATH * 2 + 16];
static HANDLE mine;
static float asked_width, asked_height;

static void take_id(const uint8_t *id, size_t len) {
    wchar_t wide[MAX_PATH] = {0};
    PWSTR base = NULL;
    MultiByteToWideChar(CP_UTF8, 0, (const char *)id, (int)min(len, 200), wide, MAX_PATH - 1);
    swprintf_s(name, ARRAYSIZE(name), L"Local\\oxy-%ls", wide);
    folder[0] = 0;
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_LocalAppData, 0, NULL, &base)) && wcslen(base) < MAX_PATH) {
        swprintf_s(folder, ARRAYSIZE(folder), L"%ls\\%ls", base, wide);
        swprintf_s(file, ARRAYSIZE(file), L"%ls\\window.ini", folder);
    }
    CoTaskMemFree(base);
}

static BOOL CALLBACK is_marked(HWND window, LPARAM found) {
    if (!GetPropW(window, name)) return TRUE;
    *(HWND *)found = window;
    return FALSE;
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
            if (IsIconic(open)) ShowWindowAsync(open, SW_RESTORE);
            SetForegroundWindow(open);
            return false;
        }
        Sleep(100);
    }
    return true;
}

static LRESULT CALLBACK on_message(HWND window, UINT message, WPARAM w, LPARAM l, UINT_PTR id, DWORD_PTR unused) {
    (void)id, (void)unused;
    if (message == WM_DESTROY || (message == WM_ENDSESSION && w)) {
        Place now = {.at = {.length = sizeof now.at}, .width = asked_width, .height = asked_height};
        if (folder[0] && GetWindowPlacement(window, &now.at)) {
            SHCreateDirectoryExW(NULL, folder, NULL);
            WritePrivateProfileStructW(L"window", L"place", &now, sizeof now, file);
        }
        RemovePropW(window, name);
    }
    return DefSubclassProc(window, message, w, l);
}

static BOOL CALLBACK is_ours(HWND window, LPARAM found) {
    wchar_t class[32];
    if (!GetClassNameW(window, class, ARRAYSIZE(class)) || (wcscmp(class, L"OxyWebview") && wcscmp(class, L"BloodUiWindowClass"))) return TRUE;
    *(HWND *)found = window;
    return FALSE;
}

// Puts this thread's window where it was when it last closed. Windows moves it when that place is on no screen now.
void oxy_window_place(const uint8_t *id, size_t len, float width, float height, bool show, bool remember) {
    HWND window = NULL;
    EnumThreadWindows(GetCurrentThreadId(), is_ours, (LPARAM)&window);
    if (!window) return;
    Place old = {0};
    if (remember) {
        take_id(id, len);
        asked_width = width, asked_height = height;
        SetPropW(window, name, window);
        SetWindowSubclass(window, on_message, 1, 0);
        if (!folder[0] || !GetPrivateProfileStructW(L"window", L"place", &old, sizeof old, file) || old.width != width || old.height != height) old = (Place){0};
    }
    if (old.at.length == sizeof old.at) {
        bool large = old.at.showCmd == SW_SHOWMAXIMIZED || (old.at.showCmd == SW_SHOWMINIMIZED && old.at.flags & WPF_RESTORETOMAXIMIZED);
        old.at.flags = 0;
        old.at.showCmd = large ? SW_SHOWMAXIMIZED : show ? SW_SHOWNORMAL : SW_HIDE;
        SetWindowPlacement(window, &old.at);
    } else if (show) {
        ShowWindow(window, SW_SHOWDEFAULT);
    }
}
