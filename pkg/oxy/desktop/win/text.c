// Text between Blood, which uses UTF-8, and Windows, which uses UTF-16.
#include "desktop.h"
#include <limits.h>

wchar_t *oxy_desktop_to_wide(const uint8_t *text, size_t len) {
    int n = len > INT_MAX ? 0 : MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, NULL, 0);
    wchar_t *out = calloc((size_t)n + 1, sizeof *out);
    if (out && n) MultiByteToWideChar(CP_UTF8, 0, (const char *)text, (int)len, out, n);
    return out;
}

// NULL when the text is not valid. A file name on Windows can be that.
char *oxy_desktop_to_utf8(const wchar_t *text) {
    int n = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text, -1, NULL, 0, NULL, NULL);
    char *out = n ? malloc((size_t)n) : NULL;
    if (out) WideCharToMultiByte(CP_UTF8, 0, text, -1, out, n, NULL, NULL);
    return out;
}
