// `pkg/ui` gives no way to change its window on Linux, so the system's title bar stays, and nothing is transparent.
#include <stdbool.h>
#include <stdint.h>

int32_t oxy_native_change_frame(bool title_bar, bool transparent) { (void)title_bar, (void)transparent; return 0; }
void oxy_native_set_area(uint32_t index, float x, float y, float width, float height, bool moves) { (void)index, (void)x, (void)y, (void)width, (void)height, (void)moves; }
void oxy_native_set_area_count(uint32_t n) { (void)n; }
