// Shared by the C files of the `oxy` command for Windows.
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// text.c. Never NULL, except without memory.
wchar_t *oxy_cli_to_wide(const uint8_t *text, size_t len);

enum { ICON_SIZES = 7 };

// icon.c. Makes a PNG picture of another size. Free `out`, also after an error.
HRESULT oxy_cli_scale(const uint8_t *png, size_t len, UINT size, uint8_t **out, DWORD *out_len);
