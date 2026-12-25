// What `oxy dev` tells the app that it runs: one `Edit` as JSON in each line of the app's standard input. Only `oxy dev`
// sets `OXY_DEV=live`, so an app that a person starts reads nothing.
#include <fcntl.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void oxy_window_add(uint32_t kind, const uint8_t *json, size_t len);

enum { EDITS = 2 }; // see `message.c`

static void follow(void);

// A program that the app starts must not wait for this pipe, so the app gets an empty input instead. This avoids the
// functions of `stdio.h`: on Windows, a program cannot end while another thread waits in one of them.
#ifdef _WIN32
#include <io.h>
#include <windows.h>
static HANDLE input;
static size_t get(char *out, size_t room) {
    DWORD got = 0;
    return ReadFile(input, out, (DWORD)room, &got, NULL) ? got : 0;
}
static DWORD WINAPI run(void *unused) { return (void)unused, follow(), 0; }
static bool start(void) {
    HANDLE self = GetCurrentProcess(), nothing = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    if (!DuplicateHandle(self, GetStdHandle(STD_INPUT_HANDLE), self, &input, 0, FALSE, DUPLICATE_SAME_ACCESS)) return false;
    int empty = _open_osfhandle((intptr_t)nothing, _O_RDONLY);
    if (empty >= 0) _dup2(empty, 0), _close(empty);
    HANDLE thread = CreateThread(NULL, 0, run, NULL, 0, NULL);
    if (thread) CloseHandle(thread);
    return thread;
}
#else
#include <pthread.h>
#include <unistd.h>
static int input;
static size_t get(char *out, size_t room) {
    ssize_t got = read(input, out, room);
    return got > 0 ? (size_t)got : 0;
}
static void *run(void *unused) { return (void)unused, follow(), NULL; }
static bool start(void) {
    input = fcntl(0, F_DUPFD_CLOEXEC, 3);
    int nothing = open("/dev/null", O_RDONLY | O_CLOEXEC);
    if (nothing >= 0) dup2(nothing, 0), close(nothing);
    pthread_t thread;
    return input >= 0 && !pthread_create(&thread, NULL, run, NULL) && !pthread_detach(thread);
}
#endif

// Runs until `oxy dev` ends, and then the app ends too.
static void follow(void) {
    size_t room = 1 << 16, len = 0;
    char *line = malloc(room);
    for (size_t got; line && (got = get(line + len, room - len));) {
        size_t begin = 0, seen = len;
        len += got;
        for (char *end; (end = memchr(line + seen, '\n', len - seen)); begin = seen = (size_t)(end - line) + 1) oxy_window_add(EDITS, (const uint8_t *)line + begin, (size_t)(end - line) - begin);
        len -= begin;
        memmove(line, line + begin, len);
        if (len < room) continue;
        char *more = realloc(line, room *= 2);
        if (!more) break;
        line = more;
    }
    free(line);
    oxy_window_add(EDITS, (const uint8_t *)"\"End\"", 5);
}

void oxy_window_follow(void) {
    static bool done;
    const char *how = getenv("OXY_DEV");
    if (done || !how || strcmp(how, "live")) return;
    done = true;
    start();
}
