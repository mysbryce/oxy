// The links of an app, for the C code of both front ends.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

const char *oxy_window_scheme(void);
bool oxy_window_is_link(const char *text);
void oxy_window_add_link(const char *text);
char *oxy_window_fill(const char *before, const char *text, const char *after);

// One for each system: the first argument of this program, as UTF-8. False when it has none.
bool oxy_window_argument(char *out, size_t room);
void oxy_window_listen(void);
void oxy_window_forward_link(void); // only on Windows
