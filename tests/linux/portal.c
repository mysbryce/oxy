// A desktop that says through its portal whether apps should be dark (1) or light (2), as GNOME and KDE do.
// Each line on its standard input is a new answer.
#include <gio/gio.h>
#include <stdio.h>

static const char about[] =
    "<node><interface name='org.freedesktop.portal.Settings'>"
    "<method name='Read'><arg type='s' direction='in'/><arg type='s' direction='in'/><arg type='v' direction='out'/></method>"
    "<signal name='SettingChanged'><arg type='s'/><arg type='s'/><arg type='v'/></signal></interface></node>";
static const char path[] = "/org/freedesktop/portal/desktop", settings[] = "org.freedesktop.portal.Settings", group[] = "org.freedesktop.appearance";
static GDBusConnection *bus;
static guint32 now;

static void on_call(GDBusConnection *c, const char *sender, const char *at, const char *interface, const char *method, GVariant *arguments, GDBusMethodInvocation *call, void *data) {
    // The older `Read` puts its answer into two variants.
    g_dbus_method_invocation_return_value(call, g_variant_new("(v)", g_variant_new_variant(g_variant_new_uint32(now))));
}

static gboolean on_line(GIOChannel *in, GIOCondition why, void *data) {
    char line[16];
    if (!fgets(line, sizeof line, stdin)) exit(0);
    now = (guint32)atoi(line);
    g_dbus_connection_emit_signal(bus, NULL, path, settings, "SettingChanged", g_variant_new("(ssv)", group, "color-scheme", g_variant_new_uint32(now)), NULL);
    return TRUE;
}

static void on_name(GDBusConnection *c, const char *name, void *data) { puts("ready"), fflush(stdout); }

int main(int count, char **words) {
    static const GDBusInterfaceVTable calls = {.method_call = on_call};
    now = (guint32)atoi(words[1]);
    bus = g_bus_get_sync(G_BUS_TYPE_SESSION, NULL, NULL);
    g_dbus_connection_register_object(bus, path, g_dbus_node_info_new_for_xml(about, NULL)->interfaces[0], &calls, NULL, NULL, NULL);
    g_bus_own_name_on_connection(bus, "org.freedesktop.portal.Desktop", 0, on_name, NULL, NULL, NULL);
    g_io_add_watch(g_io_channel_unix_new(0), G_IO_IN | G_IO_HUP, on_line, NULL);
    g_main_loop_run(g_main_loop_new(NULL, FALSE));
}
