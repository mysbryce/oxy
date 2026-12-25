// The files that the desktop opens with the app. It gives their paths, or addresses such as `file:///home/ann/a%20b.note`.
#include "../file.h"
#include "../link.h"
#include <stdlib.h>
#include <string.h>

static int digit(char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; }

char *oxy_window_file_argument(int which, bool *more) {
    char text[16384], *path = text;
    *more = oxy_window_argument(which, text, sizeof text);
    if (!*more) return NULL;
    if (!strncmp(text, "file://", 7)) {
        char *to = path = text + 7;
        for (char *from = path; *from; from++) {
            int high = *from == '%' ? digit(from[1]) : -1, low = high < 0 ? -1 : digit(from[2]);
            *to++ = low < 0 ? *from : (char)(high * 16 + low);
            if (low >= 0) from += 2;
        }
        *to = 0;
    }
    return realpath(path, NULL);
}
