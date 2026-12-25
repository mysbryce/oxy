// The files that somebody gives an app, for the C code of both front ends.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool oxy_window_has_files(void); // whether the app takes any
void oxy_window_add_file(const char *path);

// One for each system: the whole path of the file that this argument of the program names, as UTF-8. It has to be freed.
// NULL when there is no such argument or no such file.
char *oxy_window_file_argument(int which, bool *more);
