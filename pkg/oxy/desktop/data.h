// Files in the app's own data folder.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// In `win/data.c` and `linux/data.c`. NULL when the file cannot open. Writing also makes the folder.
FILE *oxy_desktop_open_data(const char *id, const char *name, const char *mode);
// Puts the file `from` in the place of `to`, in one step.
bool oxy_desktop_replace_data(const char *id, const char *from, const char *to);
