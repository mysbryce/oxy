// The menu that Blood is building.
#include "menu.h"
#include "answer.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

static Menu *building;

void oxy_desktop_add_entry(uint32_t kind, uint32_t flags, const uint8_t *text, size_t text_len, const uint8_t *message, size_t len) {
    if (!building) building = calloc(1, sizeof *building);
    if (!building) return;
    if (building->count == building->room) {
        size_t room = building->room ? building->room * 2 : 16;
        Entry *more = realloc(building->entries, room * sizeof *more);
        if (!more) return;
        building->entries = more, building->room = room;
    }
    char *name = oxy_desktop_to_text(text, text_len), *json = oxy_desktop_to_text(message, len);
    if (name && json) building->entries[building->count++] = (Entry){kind, flags, name, json};
    else free(name), free(json);
}

Menu *oxy_desktop_take_menu(void) {
    Menu *menu = building;
    building = NULL;
    return menu;
}

void oxy_desktop_free_menu(Menu *menu) {
    for (size_t i = 0; menu && i < menu->count; i++) free(menu->entries[i].text), free(menu->entries[i].message);
    if (menu) free(menu->entries);
    free(menu);
}

void oxy_desktop_choose_entry(const Menu *menu, size_t index) {
    if (!menu || index >= menu->count || menu->entries[index].kind != OXY_ITEM || menu->entries[index].flags & OXY_DISABLED) return;
    const char *json = menu->entries[index].message;
    oxy_desktop_send((const uint8_t *)json, strlen(json));
}

char *oxy_desktop_double(const char *text, char sign) {
    char *out = calloc(strlen(text) * 2 + 1, 1), *to = out;
    for (; out && *text; text++) {
        if (*text == sign) *to++ = sign;
        *to++ = *text;
    }
    return out;
}
