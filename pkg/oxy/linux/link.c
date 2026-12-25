// The arguments of the program: a link, or files.
#include "../link.h"
#include <stdio.h>

bool oxy_window_argument(int which, char *out, size_t room) {
    FILE *file = fopen("/proc/self/cmdline", "rb");
    int c = file ? 0 : EOF;
    size_t n = 0;
    for (int i = 0; i < which && c != EOF; i++) do c = getc(file); while (c > 0); // every argument ends with a zero
    if (c != EOF) c = getc(file);
    bool there = c != EOF;
    for (; c > 0 && n < room; c = getc(file)) out[n++] = (char)c;
    if (file) fclose(file);
    if (!there || n == room) return out[0] = 0, false;
    return out[n] = 0, true;
}
