// Starting with the computer: a value in the registry that Windows reads after the person signs in.
#include "desktop.h"
#include <stdio.h>

static const wchar_t KEY[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";

// Returns 0 or an error code.
int32_t oxy_desktop_start_with_computer(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, bool on) {
    (void)title, (void)title_len;
    wchar_t *name = oxy_desktop_to_wide(id, id_len);
    if (!name) return ERROR_NOT_ENOUGH_MEMORY;
    LSTATUS code = ERROR_SUCCESS;
    if (on) {
        static wchar_t program[32768], command[32770];
        DWORD n = GetModuleFileNameW(NULL, program, ARRAYSIZE(program));
        swprintf_s(command, ARRAYSIZE(command), L"\"%ls\"", program); // a path can have spaces
        code = n && n < ARRAYSIZE(program) ? RegSetKeyValueW(HKEY_CURRENT_USER, KEY, name, REG_SZ, command, (n + 3) * sizeof *command) : ERROR_BAD_PATHNAME;
    } else {
        code = RegDeleteKeyValueW(HKEY_CURRENT_USER, KEY, name);
        if (code == ERROR_FILE_NOT_FOUND) code = ERROR_SUCCESS;
    }
    free(name);
    return (int32_t)code;
}

bool oxy_desktop_starts_with_computer(const uint8_t *id, size_t id_len) {
    wchar_t *name = oxy_desktop_to_wide(id, id_len);
    bool found = name && RegGetValueW(HKEY_CURRENT_USER, KEY, name, RRF_RT_REG_SZ, NULL, NULL, NULL) == ERROR_SUCCESS;
    free(name);
    return found;
}
