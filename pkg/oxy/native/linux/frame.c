// `pkg/ui` gives no way to change its window on Linux, so the system's title bar stays, and nothing is transparent.
#include <stdbool.h>
#include <stdint.h>
#include <time.h>

int32_t oxy_native_change_frame(uint64_t window, bool title_bar, bool transparent) { (void)window, (void)title_bar, (void)transparent; return 0; }
void oxy_native_set_area(uint64_t window, uint32_t index, float x, float y, float width, float height, bool moves) { (void)window, (void)index, (void)x, (void)y, (void)width, (void)height, (void)moves; }
void oxy_native_set_area_count(uint64_t window, uint32_t n) { (void)window, (void)n; }
void oxy_native_show(uint64_t window) { (void)window; }

// Ten milliseconds, for a test that waits for the window.
void oxy_native_pause(void) { nanosleep(&(struct timespec){.tv_nsec = 10000000}, NULL); }

// The clipboard and shortcuts of `oxy.desktop` run on GLib's loop, but `pkg/ui` has a loop of its own.
// GLib is there only in an app that uses `oxy.desktop`. False when it is not.
__attribute__((weak)) int g_main_context_iteration(void *context, int may_block);

bool oxy_native_share_turn(void) {
    if (!g_main_context_iteration) return false;
    while (g_main_context_iteration(NULL, false)) {}
    return true;
}

// `pkg/ui` does not pass on the right mouse button, and its window belongs to it alone.
int64_t oxy_native_right_click(uint64_t number) { return (void)number, -1; }
