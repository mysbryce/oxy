// Shortcuts that work in every program. Each one has a message, which `update` gets when the person presses the keys.
#pragma once
#include <stddef.h>
#include <stdint.h>

// These bits are the ones of Windows.
enum { OXY_ALT = 1, OXY_CTRL = 2, OXY_SHIFT = 4, OXY_SUPER = 8 };

typedef struct Shortcut {
    struct Shortcut *next;
    int32_t id;
    uint32_t modifiers, key;
    size_t len;
    uint8_t message[];
} Shortcut;

// In `shortcut.c`, for every system.
extern Shortcut *oxy_desktop_shortcuts;
Shortcut *oxy_desktop_find_shortcut(uint32_t modifiers, uint32_t key);
Shortcut *oxy_desktop_keep_shortcut(uint32_t modifiers, uint32_t key, const uint8_t *message, size_t len);
void oxy_desktop_drop_shortcut(Shortcut *shortcut);

// Sends the message to `update`.
void oxy_desktop_press(const Shortcut *shortcut);
