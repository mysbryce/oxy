// Shared by the C files for Windows.
#pragma once
#include "../answer.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

// text.c
wchar_t *oxy_desktop_to_wide(const uint8_t *text, size_t len);
char *oxy_desktop_to_utf8(const wchar_t *text);
