// Files in the app's own data folder.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// In `win/data.c` and `linux/data.c`. NULL when the file cannot open. Writing also makes the folder.
FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode);
bool oxy_desktop_has_data(const char *id, const char *name);
// Puts the file `from` in the place of `to`, in one step.
bool oxy_desktop_replace_data(const char *id, const char *from, const char *to);
// Returns 0, also when there is no such file, or an error code.
int32_t oxy_desktop_delete_data(const char *id, const char *name);

// In `data.c`. Copies text from Blood, and ends it with a zero.
char *oxy_desktop_to_text(const uint8_t *text, size_t len);
// The whole file, with a zero after it, or NULL. Free it with `free`.
char *oxy_desktop_read_data(const char *id, const char *name, size_t *len);
// The old file stays until the new one is complete.
bool oxy_desktop_write_data(const char *id, const char *name, const void *data, size_t len);
