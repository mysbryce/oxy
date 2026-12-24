// What the C files for menus on Windows share.
#pragma once
#include "../menu.h"
#include "desktop.h"

// Shows a menu at a place on the screen, and waits until the person chooses an entry or closes it.
void oxy_desktop_pop_up(HWND owner, const Menu *menu, POINT at);
