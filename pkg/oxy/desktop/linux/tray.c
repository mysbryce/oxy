// The icon in the tray, over D-Bus, because GTK 4 has nothing for it. The desktop draws the icon and its menu, and asks for
// them here: https://www.freedesktop.org/wiki/Specifications/StatusNotifierItem and `com.canonical.dbusmenu`.
#include "../data.h"
#include "../menu.h"
#include <gtk/gtk.h>
#include <stdlib.h>
#include <unistd.h>

#define HOST "org.kde.StatusNotifierWatcher"

static const char INTERFACES[] =
    "<node><interface name='org.kde.StatusNotifierItem'>"
    "<property name='Category' type='s' access='read'/><property name='Id' type='s' access='read'/>"
    "<property name='Title' type='s' access='read'/><property name='Status' type='s' access='read'/>"
    "<property name='WindowId' type='i' access='read'/><property name='IconName' type='s' access='read'/>"
    "<property name='ItemIsMenu' type='b' access='read'/><property name='Menu' type='o' access='read'/>"
    "<property name='ToolTip' type='(sa(iiay)ss)' access='read'/>"
    "<method name='Activate'><arg type='i' direction='in'/><arg type='i' direction='in'/></method>"
    "<method name='SecondaryActivate'><arg type='i' direction='in'/><arg type='i' direction='in'/></method>"
    "<method name='ContextMenu'><arg type='i' direction='in'/><arg type='i' direction='in'/></method>"
    "<method name='Scroll'><arg type='i' direction='in'/><arg type='s' direction='in'/></method>"
    "</interface><interface name='com.canonical.dbusmenu'>"
    "<property name='Version' type='u' access='read'/><property name='TextDirection' type='s' access='read'/>"
    "<property name='Status' type='s' access='read'/><property name='IconThemePath' type='as' access='read'/>"
    "<method name='GetLayout'><arg type='i' direction='in'/><arg type='i' direction='in'/><arg type='as' direction='in'/>"
    "<arg type='u' direction='out'/><arg type='(ia{sv}av)' direction='out'/></method>"
    "<method name='GetGroupProperties'><arg type='ai' direction='in'/><arg type='as' direction='in'/><arg type='a(ia{sv})' direction='out'/></method>"
    "<method name='GetProperty'><arg type='i' direction='in'/><arg type='s' direction='in'/><arg type='v' direction='out'/></method>"
    "<method name='Event'><arg type='i' direction='in'/><arg type='s' direction='in'/><arg type='v' direction='in'/><arg type='u' direction='in'/></method>"
    "<method name='EventGroup'><arg type='a(isvu)' direction='in'/><arg type='ai' direction='out'/></method>"
    "<method name='AboutToShow'><arg type='i' direction='in'/><arg type='b' direction='out'/></method>"
    "<method name='AboutToShowGroup'><arg type='ai' direction='in'/><arg type='ai' direction='out'/><arg type='ai' direction='out'/></method>"
    "<signal name='LayoutUpdated'><arg type='u'/><arg type='i'/></signal>"
    "</interface></node>";

static struct {
    GDBusConnection *bus;
    Menu *menu; // NULL when there is no icon
    char *id, *title, *name; // `name` is the app's name on the bus
    guint item, entries, owner, watch;
    uint32_t version; // of the menu
} tray;

// What an entry looks like. Its number is its index plus 1, and 0 is the menu itself.
static GVariant *look_of(size_t number) {
    GVariantBuilder out;
    g_variant_builder_init(&out, G_VARIANT_TYPE_VARDICT);
    const Entry *e = number ? &tray.menu->entries[number - 1] : NULL;
    if (!e || e->kind == OXY_SUBMENU) g_variant_builder_add(&out, "{sv}", "children-display", g_variant_new_string("submenu"));
    if (e && e->kind == OXY_SEPARATOR) g_variant_builder_add(&out, "{sv}", "type", g_variant_new_string("separator"));
    if (e && e->kind != OXY_SEPARATOR) {
        char *text = oxy_desktop_double(e->text, '_');
        g_variant_builder_add(&out, "{sv}", "label", g_variant_new_string(text ? text : ""));
        free(text);
    }
    if (e && e->flags & OXY_DISABLED) g_variant_builder_add(&out, "{sv}", "enabled", g_variant_new_boolean(false));
    if (e && e->flags & OXY_CAN_CHECK) {
        g_variant_builder_add(&out, "{sv}", "toggle-type", g_variant_new_string("checkmark"));
        g_variant_builder_add(&out, "{sv}", "toggle-state", g_variant_new_int32(e->flags & OXY_CHECKED ? 1 : 0));
    }
    return g_variant_builder_end(&out);
}

// An entry with what is inside it, down to `depth`, or all of it when that is negative. `at` is the entry after it.
static GVariant *layout(size_t number, size_t *at, int32_t depth) {
    GVariantBuilder inside;
    g_variant_builder_init(&inside, G_VARIANT_TYPE("av"));
    bool has_more = !number || tray.menu->entries[number - 1].kind == OXY_SUBMENU;
    while (has_more && *at < tray.menu->count) {
        size_t index = (*at)++;
        if (tray.menu->entries[index].kind == OXY_END) break;
        GVariant *child = g_variant_ref_sink(layout(index + 1, at, depth < 0 ? depth : depth - 1));
        if (depth) g_variant_builder_add(&inside, "v", child);
        g_variant_unref(child);
    }
    return g_variant_new("(i@a{sv}av)", (int32_t)number, look_of(number), &inside);
}

static bool is_entry(int32_t number) { return number >= 0 && (size_t)number <= tray.menu->count && (!number || tray.menu->entries[number - 1].kind != OXY_END); }

static void event(int32_t number, const char *kind) {
    if (number > 0 && is_entry(number) && g_str_equal(kind, "clicked")) oxy_desktop_choose_entry(tray.menu, (size_t)number - 1);
}

static GVariant *looks(GVariantIter *numbers) {
    GVariantBuilder out;
    g_variant_builder_init(&out, G_VARIANT_TYPE("a(ia{sv})"));
    int32_t number;
    if (g_variant_iter_n_children(numbers)) {
        while (g_variant_iter_next(numbers, "i", &number)) if (is_entry(number)) g_variant_builder_add(&out, "(i@a{sv})", number, look_of((size_t)number));
    } else {
        for (number = 0; (size_t)number <= tray.menu->count; number++) if (is_entry(number)) g_variant_builder_add(&out, "(i@a{sv})", number, look_of((size_t)number));
    }
    return g_variant_new("(a(ia{sv}))", &out);
}

// The answer to a question about the menu, or NULL when it names no entry.
static GVariant *answer(const char *method, GVariant *asked) {
    int32_t number = 0;
    if (g_str_equal(method, "GetLayout")) {
        int32_t depth;
        g_variant_get(asked, "(iias)", &number, &depth, NULL);
        size_t at = (size_t)number;
        return is_entry(number) ? g_variant_new("(u@(ia{sv}av))", tray.version, layout((size_t)number, &at, depth)) : NULL;
    }
    if (g_str_equal(method, "GetGroupProperties")) {
        g_autoptr(GVariantIter) numbers = NULL;
        g_variant_get(asked, "(aias)", &numbers, NULL);
        return looks(numbers);
    }
    if (g_str_equal(method, "GetProperty")) {
        const char *name;
        g_variant_get(asked, "(i&s)", &number, &name);
        g_autoptr(GVariant) look = is_entry(number) ? g_variant_ref_sink(look_of((size_t)number)) : NULL;
        g_autoptr(GVariant) value = look ? g_variant_lookup_value(look, name, NULL) : NULL;
        return value ? g_variant_new("(v)", value) : NULL;
    }
    if (g_str_equal(method, "Event")) {
        const char *kind;
        g_variant_get(asked, "(i&svu)", &number, &kind, NULL, NULL);
        event(number, kind);
        return g_variant_new("()");
    }
    if (g_str_equal(method, "EventGroup")) {
        g_autoptr(GVariantIter) events = NULL;
        const char *kind;
        g_variant_get(asked, "(a(isvu))", &events);
        while (g_variant_iter_next(events, "(i&svu)", &number, &kind, NULL, NULL)) event(number, kind);
        return g_variant_new("(ai)", NULL);
    }
    if (g_str_equal(method, "AboutToShow")) return g_variant_new("(b)", false);
    if (g_str_equal(method, "AboutToShowGroup")) return g_variant_new("(aiai)", NULL, NULL);
    return g_variant_new("()"); // the icon's own methods: the desktop opens the menu itself
}

static void called(GDBusConnection *bus, const char *sender, const char *path, const char *interface, const char *method, GVariant *asked, GDBusMethodInvocation *call, gpointer unused) {
    (void)bus, (void)sender, (void)path, (void)interface, (void)unused;
    GVariant *out = tray.menu ? answer(method, asked) : NULL;
    if (out) g_dbus_method_invocation_return_value(call, out);
    else g_dbus_method_invocation_return_error(call, G_DBUS_ERROR, G_DBUS_ERROR_INVALID_ARGS, "There is no such entry");
}

static GVariant *read_property(GDBusConnection *bus, const char *sender, const char *path, const char *interface, const char *name, GError **error, gpointer unused) {
    (void)bus, (void)sender, (void)path, (void)error, (void)unused;
    if (g_str_equal(interface, "com.canonical.dbusmenu")) {
        if (g_str_equal(name, "Version")) return g_variant_new_uint32(3);
        if (g_str_equal(name, "IconThemePath")) return g_variant_new("as", NULL);
        return g_variant_new_string(g_str_equal(name, "Status") ? "normal" : "ltr");
    }
    if (g_str_equal(name, "WindowId")) return g_variant_new_int32(0);
    if (g_str_equal(name, "ItemIsMenu")) return g_variant_new_boolean(true);
    if (g_str_equal(name, "Menu")) return g_variant_new_object_path("/MenuBar");
    if (g_str_equal(name, "ToolTip")) return g_variant_new("(sa(iiay)ss)", "", NULL, tray.title, "");
    // The `.deb` of `oxy build` adds an icon with the app's name to the system.
    char *file = g_strdup_printf("/usr/share/icons/hicolor/256x256/apps/%s.png", tray.id);
    const char *icon = g_file_test(file, G_FILE_TEST_EXISTS) ? tray.id : "application-x-executable";
    g_free(file);
    const char *text = g_str_equal(name, "Category") ? "ApplicationStatus" : g_str_equal(name, "Id") ? tray.id : g_str_equal(name, "Title") ? tray.title : g_str_equal(name, "Status") ? "Active"
        : icon;
    return g_variant_new_string(text);
}

static const GDBusInterfaceVTable ANSWERS = {.method_call = called, .get_property = read_property};

// Says whether the tray has the icon, for `close_to_tray` in `oxy.webview`.
static void mark(bool shown) {
    GdkDisplay *display = gtk_is_initialized() ? gdk_display_get_default() : NULL;
    if (display) g_object_set_data(G_OBJECT(display), "oxy-tray-icon", GINT_TO_POINTER(shown));
    if (!display || shown) return;
    // Nobody could open a window again that `close_to_tray` has hidden, so it comes back.
    g_autoptr(GList) windows = gtk_window_list_toplevels();
    for (GList *at = windows; at; at = at->next) if (g_object_get_data(at->data, "oxy-in-tray")) gtk_window_present(at->data);
}

// A tray is there now. This also runs when it starts later, or again.
static void tray_started(GDBusConnection *bus, const char *name, const char *owner, gpointer unused) {
    (void)name, (void)owner, (void)unused;
    mark(true);
    g_dbus_connection_call(bus, HOST, "/StatusNotifierWatcher", HOST, "RegisterStatusNotifierItem", g_variant_new("(s)", tray.name), NULL, G_DBUS_CALL_FLAGS_NONE, -1, NULL, NULL, NULL);
}

static void tray_ended(GDBusConnection *bus, const char *name, gpointer unused) {
    (void)bus, (void)name, (void)unused;
    mark(false);
}

static bool start(void) {
    if (!tray.bus) tray.bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    if (!tray.bus) return false;
    g_autoptr(GDBusNodeInfo) all = g_dbus_node_info_new_for_xml(INTERFACES, NULL);
    tray.item = g_dbus_connection_register_object(tray.bus, "/StatusNotifierItem", all->interfaces[0], &ANSWERS, NULL, NULL, NULL);
    tray.entries = g_dbus_connection_register_object(tray.bus, "/MenuBar", all->interfaces[1], &ANSWERS, NULL, NULL, NULL);
    if (!tray.name) tray.name = g_strdup_printf("org.kde.StatusNotifierItem-%d-1", (int)getpid());
    tray.owner = g_bus_own_name_on_connection(tray.bus, tray.name, G_BUS_NAME_OWNER_FLAGS_NONE, NULL, NULL, NULL, NULL);
    tray.watch = g_bus_watch_name_on_connection(tray.bus, HOST, G_BUS_NAME_WATCHER_FLAGS_NONE, tray_started, tray_ended, NULL, NULL);
    return true;
}

// The tray takes the icon away when its name leaves the bus, as it does when the app ends.
static void stop(void) {
    if (!tray.watch) return;
    mark(false);
    g_bus_unwatch_name(tray.watch), g_bus_unown_name(tray.owner);
    g_dbus_connection_unregister_object(tray.bus, tray.item), g_dbus_connection_unregister_object(tray.bus, tray.entries);
    tray.watch = 0;
}

static bool has_tray(void) {
    g_autoptr(GVariant) out = g_dbus_connection_call_sync(tray.bus, "org.freedesktop.DBus", "/", "org.freedesktop.DBus", "NameHasOwner", g_variant_new("(s)", HOST), G_VARIANT_TYPE("(b)"), G_DBUS_CALL_FLAGS_NONE, 1000, NULL, NULL);
    gboolean found = false;
    if (out) g_variant_get(out, "(b)", &found);
    return found;
}

// Returns 0, or -1 when the desktop has no tray now. The icon still appears when one starts later.
int32_t oxy_desktop_set_tray(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len) {
    oxy_desktop_free_menu(tray.menu);
    tray.menu = oxy_desktop_take_menu();
    tray.version++;
    if (!tray.menu) return stop(), 0;
    g_free(tray.id), g_free(tray.title);
    tray.id = g_strndup((const char *)id, id_len), tray.title = g_strndup((const char *)title, title_len);
    if (!tray.watch && !start()) return -1;
    g_dbus_connection_emit_signal(tray.bus, NULL, "/MenuBar", "com.canonical.dbusmenu", "LayoutUpdated", g_variant_new("(ui)", tray.version, 0), NULL);
    return has_tray() ? 0 : -1;
}
