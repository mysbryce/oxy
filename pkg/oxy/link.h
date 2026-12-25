// The links of an app, for the C code of both front ends.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool oxy_window_is_link(const char *text);
void oxy_window_add_link(const char *text);
char *oxy_window_fill(const char *before, const char *text, const char *after);

// One for each system: an argument of this program, as UTF-8, from 1. False when it has none.
bool oxy_window_argument(int which, char *out, size_t room);
void oxy_window_listen(void);
