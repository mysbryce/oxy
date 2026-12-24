// The list of shortcuts that the app has now.
#include "shortcut.h"
#include <stdlib.h>
#include <string.h>

Shortcut *oxy_desktop_shortcuts;
static int32_t last_id;

// In the package `oxy`. A test of `update` without a window does not have it, and must still build.
__attribute__((weak)) void oxy_window_add_message(const uint8_t *json, size_t len);

void oxy_desktop_press(const Shortcut *shortcut) {
    if (oxy_window_add_message) oxy_window_add_message(shortcut->message, shortcut->len);
}

Shortcut *oxy_desktop_find_shortcut(uint32_t modifiers, uint32_t key) {
    Shortcut *s = oxy_desktop_shortcuts;
    while (s && (s->modifiers != modifiers || s->key != key)) s = s->next;
    return s;
}

Shortcut *oxy_desktop_keep_shortcut(uint32_t modifiers, uint32_t key, const uint8_t *message, size_t len) {
    Shortcut *s = malloc(sizeof *s + len);
    if (!s) return NULL;
    *s = (Shortcut){.next = oxy_desktop_shortcuts, .id = ++last_id, .modifiers = modifiers, .key = key, .len = len};
    memcpy(s->message, message, len);
    return oxy_desktop_shortcuts = s;
}

void oxy_desktop_drop_shortcut(Shortcut *shortcut) {
    Shortcut **at = &oxy_desktop_shortcuts;
    while (*at && *at != shortcut) at = &(*at)->next;
    if (*at) *at = shortcut->next;
    free(shortcut);
}
