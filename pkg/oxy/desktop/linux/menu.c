// The menu bar of a window, and menus at the mouse. Both need a window that GTK made, so a native app has neither.
#include "../menu.h"
#include <gtk/gtk.h>

GtkWindow *oxy_desktop_window(void); // in `window.c`

static void chosen(GSimpleAction *action, GVariant *unused, gpointer menu) {
    (void)unused;
    oxy_desktop_choose_entry(menu, GPOINTER_TO_SIZE(g_object_get_data(G_OBJECT(action), "index")));
}

static void add_action(GSimpleActionGroup *actions, const Menu *menu, size_t index, const char *name) {
    uint32_t flags = menu->entries[index].flags;
    GSimpleAction *action = flags & OXY_CAN_CHECK ? g_simple_action_new_stateful(name, NULL, g_variant_new_boolean(flags & OXY_CHECKED)) : g_simple_action_new(name, NULL);
    g_simple_action_set_enabled(action, !(flags & OXY_DISABLED));
    g_object_set_data(G_OBJECT(action), "index", GSIZE_TO_POINTER(index));
    g_signal_connect(action, "activate", G_CALLBACK(chosen), (gpointer)menu);
    g_action_map_add_action(G_ACTION_MAP(actions), G_ACTION(action));
    g_object_unref(action);
}

// GTK draws a line between two sections, so each separator starts a new one.
static GMenu *read_entries(const Menu *menu, size_t *at, GSimpleActionGroup *actions) {
    GMenu *all = NULL, *section = g_menu_new();
    while (*at < menu->count) {
        size_t index = (*at)++;
        const Entry *e = &menu->entries[index];
        if (e->kind == OXY_END) break;
        if (e->kind == OXY_SEPARATOR) {
            if (!all) all = g_menu_new();
            g_menu_append_section(all, NULL, G_MENU_MODEL(section));
            g_object_unref(section);
            section = g_menu_new();
            continue;
        }
        char *text = oxy_desktop_double(e->text, '_');
        if (e->kind == OXY_SUBMENU) {
            GMenu *inside = read_entries(menu, at, actions);
            g_menu_append_submenu(section, text, G_MENU_MODEL(inside));
            g_object_unref(inside);
        } else {
            char name[40] = "oxy.";
            g_snprintf(name + 4, sizeof name - 4, "entry%zu", index);
            add_action(actions, menu, index, name + 4);
            g_menu_append(section, text, name);
        }
        free(text);
    }
    if (!all) return section;
    g_menu_append_section(all, NULL, G_MENU_MODEL(section));
    g_object_unref(section);
    return all;
}

// The actions keep `menu` until the widget that shows it is gone.
static GMenu *read_menu(Menu *menu, GSimpleActionGroup **actions) {
    size_t at = 0;
    *actions = g_simple_action_group_new();
    g_object_set_data_full(G_OBJECT(*actions), "menu", menu, (GDestroyNotify)oxy_desktop_free_menu);
    return read_entries(menu, &at, *actions);
}

// The box around the page, which `oxy.webview` makes for each window.
static GtkWidget *content(void) {
    g_autoptr(GtkWindow) window = oxy_desktop_window();
    GtkWidget *box = window ? gtk_window_get_child(window) : NULL;
    return GTK_IS_BOX(box) ? box : NULL;
}

// Returns 0, or -1 without a window.
int32_t oxy_desktop_set_menu(void) {
    static GtkWidget *box, *bar; // GTK sets both to NULL when the window closes
    Menu *menu = oxy_desktop_take_menu();
    // The first call comes from the app's own window. A later one can come from another window, and still means this one.
    if (!box) g_set_weak_pointer(&box, content());
    if (!box) {
        oxy_desktop_free_menu(menu);
        return -1;
    }
    if (!menu) {
        if (bar) gtk_box_remove(GTK_BOX(box), bar);
        return 0;
    }
    GSimpleActionGroup *actions;
    GMenu *model = read_menu(menu, &actions);
    if (!bar) {
        g_set_weak_pointer(&bar, gtk_popover_menu_bar_new_from_model(NULL));
        gtk_box_prepend(GTK_BOX(box), bar);
    }
    gtk_widget_insert_action_group(bar, "oxy", G_ACTION_GROUP(actions));
    gtk_popover_menu_bar_set_menu_model(GTK_POPOVER_MENU_BAR(bar), G_MENU_MODEL(model));
    g_object_unref(actions), g_object_unref(model);
    return 0;
}

static gboolean drop(gpointer shown) {
    if (gtk_widget_get_parent(shown)) gtk_widget_unparent(shown);
    return G_SOURCE_REMOVE;
}

// Later, because GTK tells the entry only after the menu has closed.
static void closed(GtkPopover *shown, gpointer unused) {
    (void)unused;
    g_idle_add_full(G_PRIORITY_DEFAULT_IDLE, drop, g_object_ref(shown), g_object_unref);
}

// Where the mouse is in `widget`, or the nearest place in it: a key can open the menu while the mouse is somewhere else.
static GdkRectangle mouse_in(GtkWidget *widget) {
    GtkNative *window = gtk_widget_get_native(widget);
    GdkSurface *surface = gtk_native_get_surface(window);
    double x = 0, y = 0, left = 0, top = 0;
    gdk_surface_get_device_position(surface, gdk_seat_get_pointer(gdk_display_get_default_seat(gdk_surface_get_display(surface))), &x, &y, NULL);
    gtk_native_get_surface_transform(window, &left, &top);
    graphene_point_t at = {(float)(x - left), (float)(y - top)}, inside = {0};
    if (!gtk_widget_compute_point(GTK_WIDGET(window), widget, &at, &inside)) inside = (graphene_point_t){0};
    return (GdkRectangle){CLAMP((int)inside.x, 0, gtk_widget_get_width(widget)), CLAMP((int)inside.y, 0, gtk_widget_get_height(widget)), 1, 1};
}

// Returns 0, or -1 without a window.
int32_t oxy_desktop_show_menu(void) {
    Menu *menu = oxy_desktop_take_menu();
    GtkWidget *box = content();
    if (!box || !menu) {
        oxy_desktop_free_menu(menu);
        return box ? 0 : -1;
    }
    GSimpleActionGroup *actions;
    GMenu *model = read_menu(menu, &actions);
    GtkWidget *shown = gtk_popover_menu_new_from_model_full(G_MENU_MODEL(model), GTK_POPOVER_MENU_NESTED);
    gtk_widget_insert_action_group(shown, "oxy", G_ACTION_GROUP(actions));
    g_object_unref(actions), g_object_unref(model);
    gtk_widget_set_parent(shown, box);
    GdkRectangle mouse = mouse_in(box);
    gtk_popover_set_pointing_to(GTK_POPOVER(shown), &mouse);
    gtk_popover_set_has_arrow(GTK_POPOVER(shown), false);
    gtk_widget_set_halign(shown, GTK_ALIGN_START);
    g_signal_connect(shown, "closed", G_CALLBACK(closed), NULL);
    gtk_popover_popup(GTK_POPOVER(shown));
    return 0;
}
