// What the C code of every system shares: the path that a dialog gave, until Blood takes it.
#pragma once
#include <stddef.h>
#include <stdint.h>

// Keep these in step with `desktop.blood`.
enum { OXY_OPEN_FILE = 0, OXY_OPEN_FOLDER = 1, OXY_SAVE_FILE = 2 };

// Keeps `path`, which must come from `malloc`, and returns its length. Every C name in an app shares one list, so the
// names that several files use start with `oxy_desktop_`.
int64_t oxy_desktop_keep(char *path);

// Sends a message to `update`, as JSON. In `message.c`.
void oxy_desktop_send(const uint8_t *json, size_t len);
