// Linux installs apps with its own tools. This only lets a developer look at the window there.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

void oxy_window_add_message(const uint8_t *json, size_t len);

bool oxy_installer_unpack(const uint8_t *id, size_t len) { return (void)id, (void)len, false; }

int32_t oxy_installer_about(uint32_t which, uint8_t *out, size_t room) {
    const char *text = which == 0 ? "My app" : which == 1 ? "1.0.0" : "";
    size_t len = strlen(text);
    if (len > room) return 0;
    memcpy(out, text, len);
    return (int32_t)len;
}

void oxy_installer_start(void) { oxy_window_add_message((const uint8_t *)"\"Done\"", 6); }
void oxy_installer_open(void) {}
bool oxy_installer_is_update(void) { return false; }
