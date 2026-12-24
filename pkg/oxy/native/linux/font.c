// Finds the font files of the app.
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// A name without a folder in front is next to the program. Returns the length of the full path.
int32_t oxy_native_font_file(const uint8_t *file, size_t len, uint8_t *out, size_t room) {
    char program[2048] = {0};
    char *slash = readlink("/proc/self/exe", program, sizeof program - 1) > 0 ? strrchr(program, '/') : NULL;
    if (!slash || (len && file[0] == '/')) slash = program;
    int n = snprintf((char *)out, room, "%.*s%.*s", (int)(slash == program ? 0 : slash + 1 - program), program, (int)len, (const char *)file);
    return n > 0 && (size_t)n < room ? n : 0;
}
