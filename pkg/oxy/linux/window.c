// Nothing to do here on Linux. See `window.blood`.
#include <stddef.h>
#include <stdint.h>

bool oxy_window_first(const uint8_t *id, size_t len) { return (void)id, (void)len, true; }
void oxy_window_place(const uint8_t *app, size_t app_len, const uint8_t *name, size_t name_len, float width, float height, bool show, bool remember) { (void)app, (void)app_len, (void)name, (void)name_len, (void)width, (void)height, (void)show, (void)remember; }
void oxy_window_listen(void) {}
