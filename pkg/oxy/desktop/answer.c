// Holds the path that a dialog gave, until Blood takes it.
#include "answer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *kept;

bool oxy_desktop_nobody_answers(void) {
    if (!getenv("OXY_TEST")) return false;
    fputs("oxy: nobody can answer a file dialog in a test, so it gives `.None`\n", stderr);
    return true;
}

int64_t oxy_desktop_keep(char *path) {
    free(kept);
    kept = path;
    return (int64_t)strlen(path);
}

// Moves the path into `out`, which must have exactly the length that `oxy_desktop_choose` returned.
void oxy_desktop_take(uint8_t *out, size_t len) {
    if (kept && strlen(kept) == len) memcpy(out, kept, len);
    free(kept);
    kept = NULL;
}
