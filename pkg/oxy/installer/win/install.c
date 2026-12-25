// Installs the app on a thread of its own, and tells the window how far it is.
#include "installer.h"
#include <shlobj.h>

void oxy_window_send(const char *json); // in the package `oxy`

static struct { long total, done; int phase, percent; wchar_t error[500]; } work;

static void send_percent(int percent) {
    if (percent <= work.percent) return;
    char json[32];
    work.percent = percent;
    snprintf(json, sizeof json, "{\"Progress\":%d}", percent);
    oxy_window_send(json);
}

// Windows counts twice from zero: first it plans the work, and then it does it.
// https://learn.microsoft.com/windows/win32/msi/parsing-windows-installer-messages
static void take_progress(MSIHANDLE row) {
    int amount = MsiRecordGetInteger(row, 2);
    switch (MsiRecordGetInteger(row, 1)) {
    case 0: work.total = amount, work.done = 0, work.phase++; return;
    case 2: work.done += amount; break;
    case 3: work.total += amount; return;
    default: return;
    }
    if (work.total <= 0) return;
    int part = (int)(100LL * min(work.done, work.total) / work.total);
    send_percent(min(work.phase == 1 ? part * 3 / 10 : 30 + part * 7 / 10, 99));
}

static INT WINAPI on_message(void *unused, UINT kind, MSIHANDLE row) {
    (void)unused;
    DWORD room = ARRAYSIZE(work.error);
    switch (kind & 0xFF000000) {
    case INSTALLMESSAGE_PROGRESS: if (row) take_progress(row); return IDOK;
    case INSTALLMESSAGE_FATALEXIT:
    case INSTALLMESSAGE_ERROR: if (row) MsiFormatRecordW(0, row, work.error, &room); return IDOK;
    }
    return 0;
}

static void send_failure(UINT code) {
    if (!work.error[0] && !FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, code, 0, work.error, ARRAYSIZE(work.error), NULL)) swprintf_s(work.error, ARRAYSIZE(work.error), L"Windows error %u", code);
    char text[1500], json[3100] = "{\"Failed\":\"";
    int len = WideCharToMultiByte(CP_UTF8, 0, work.error, -1, text, sizeof text, NULL, NULL);
    size_t at = strlen(json);
    for (int i = 0; i < len - 1; i++) {
        unsigned char c = (unsigned char)text[i];
        if (c == '"' || c == '\\') json[at++] = '\\';
        json[at++] = c < 32 ? ' ' : (char)c;
    }
    strcpy(json + at, "\"}");
    oxy_window_send(json);
}

// `oxy.update` names the process of the app that this replaces.
static DWORD old_app(void) {
    wchar_t text[16];
    DWORD n = GetEnvironmentVariableW(L"OXY_UPDATE", text, ARRAYSIZE(text));
    return n && n < ARRAYSIZE(text) ? wcstoul(text, NULL, 10) : 0;
}

bool oxy_installer_is_update(void) { return old_app() != 0; }

// Windows cannot replace a program that runs. False when it still runs after a minute.
static bool wait_for_old_app(void) {
    HANDLE app = old_app() ? OpenProcess(SYNCHRONIZE, FALSE, old_app()) : NULL;
    if (!app) return true;
    DWORD ended = WaitForSingleObject(app, 60000);
    CloseHandle(app);
    return ended == WAIT_OBJECT_0;
}

static DWORD WINAPI install(void *unused) {
    (void)unused;
    wchar_t path[MAX_PATH * 2];
    if (!oxy_installer_find_msi(path, ARRAYSIZE(path))) { // a preview
        for (int i = 4; i < 100; i += 4) send_percent(i), Sleep(40);
        return oxy_window_send("\"Done\""), 0;
    }
    if (!wait_for_old_app()) return send_failure(ERROR_SHARING_VIOLATION), 0; // its text says that another process uses the file
    MsiSetInternalUI(INSTALLUILEVEL_NONE, NULL);
    MsiSetExternalUIRecord(on_message, INSTALLLOGMODE_PROGRESS | INSTALLLOGMODE_ERROR | INSTALLLOGMODE_FATALEXIT, NULL, NULL);
    UINT code = MsiInstallProductW(path, L"REBOOT=ReallySuppress");
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL); // the file manager then shows the app's icon on its files
    if (code == ERROR_SUCCESS || code == ERROR_SUCCESS_REBOOT_REQUIRED) oxy_window_send("\"Done\"");
    else send_failure(code);
    return 0;
}

void oxy_installer_start(void) {
    memset(&work, 0, sizeof work);
    HANDLE thread = CreateThread(NULL, 0, install, NULL, 0, NULL);
    if (thread) CloseHandle(thread);
    else send_failure(GetLastError());
}
