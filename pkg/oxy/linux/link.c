// The link that started the app.
#include "../link.h"
#include <stdio.h>
#include <string.h>

bool oxy_window_argument(char *out, size_t room) {
    FILE *file = fopen("/proc/self/cmdline", "rb");
    size_t n = file ? fread(out, 1, room - 1, file) : 0;
    if (file) fclose(file);
    out[n] = 0;
    size_t program = strlen(out) + 1; // every argument ends with a zero
    if (program >= n) return false;
    memmove(out, out + program, n - program + 1);
    return true;
}
