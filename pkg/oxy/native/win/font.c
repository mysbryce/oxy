// Finds the font files of the app.
#include <stdint.h>
#include <string.h>
#include <windows.h>

// A name without a drive or a computer (`\\name\`) in front is next to the program. Returns the length of the full path.
int32_t oxy_native_font_file(const uint8_t *file, size_t len, uint8_t *out, size_t room) {
    wchar_t path[2048];
    DWORD n = len > 1 && (file[1] == ':' || (file[0] == '\\' && file[1] == '\\')) ? 0 : GetModuleFileNameW(NULL, path, ARRAYSIZE(path));
    while (n && path[n - 1] != L'\\') n--;
    int more = MultiByteToWideChar(CP_UTF8, 0, (const char *)file, (int)len, path + n, (int)(ARRAYSIZE(path) - n - 1));
    if (more <= 0) return 0;
    path[n + more] = 0;
    for (wchar_t *at = path; *at; at++) if (*at == L'/') *at = L'\\';
    return WideCharToMultiByte(CP_UTF8, 0, path, (int)(n + more), (char *)out, (int)room, NULL, NULL);
}
