// Messages for `update`, from shortcuts and menus.
#include "answer.h"

// In the package `oxy`. A test of `update` without a window does not have it, and must still build. Only one file may say
// this, because Windows takes a second weak symbol for a duplicate.
__attribute__((weak)) void oxy_window_add_message(const uint8_t *json, size_t len);

void oxy_desktop_send(const uint8_t *json, size_t len) {
    if (oxy_window_add_message) oxy_window_add_message(json, len);
}
