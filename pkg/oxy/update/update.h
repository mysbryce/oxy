// Shared by the C files for Windows. The work happens on one thread, which tells `update.blood` with events: `r` and the text
// that it read, `p` and a percentage, `d` when the installer is here, `f` and what went wrong.
#pragma once
#include <windows.h>
#include <stdbool.h>
#include <stdint.h>

// Gets every piece of an answer, and how long it will be, or 0. False stops the download.
typedef bool (*Take)(void *own, const uint8_t *data, DWORD len, uint64_t total);

bool oxy_update_http(const wchar_t *url, Take take, void *own);
void oxy_update_tell(char kind, const char *text);
extern wchar_t oxy_update_file[MAX_PATH * 2]; // the installer, once its hash is right
