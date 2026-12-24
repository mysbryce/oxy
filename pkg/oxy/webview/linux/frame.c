// The window's frame: an app can hide the system's title bar, and show what is behind the window.
#include "webview.h"

// Runs in the relay's world, after the relay's own check that this is the app's site. Sends 1 for a press and 2 for a double click.
const char OXY_WEBVIEW_DRAG[] =
    "  window.addEventListener('mousedown', (event) => {\n"
    "    if (!event.isTrusted || event.defaultPrevented || event.button !== 0) return;\n"
    "    if ((event.target.closest('[data-oxy-drag]')?.dataset.oxyDrag ?? 'false') === 'false') return;\n"
    "    if (event.target.closest('a, button, input, label, select, summary, textarea')) return;\n"
    "    webkit.messageHandlers.oxyDrag.postMessage(event.detail);\n"
    "  });\n";

static void dragged(WebKitUserContentManager *content, JSCValue *clicks, gpointer data) {
    (void)content;
    const Window *w = data;
    if (!w->window) return;
    GtkWindow *window = GTK_WINDOW(w->window);
    if (jsc_value_to_int32(clicks) == 2) {
        if (gtk_window_is_maximized(window)) gtk_window_unmaximize(window);
        else gtk_window_maximize(window);
        return;
    }
    GdkSurface *surface = gtk_native_get_surface(GTK_NATIVE(window));
    GdkDevice *mouse = gdk_seat_get_pointer(gdk_display_get_default_seat(gdk_surface_get_display(surface)));
    double x = 0, y = 0;
    gdk_surface_get_device_position(surface, mouse, &x, &y, NULL);
    gdk_toplevel_begin_move(GDK_TOPLEVEL(surface), mouse, GDK_BUTTON_PRIMARY, x, y, GDK_CURRENT_TIME);
}

void oxy_webview_listen_for_drag(Window *w, WebKitUserContentManager *content, const char *world) {
    g_signal_connect(content, "script-message-received::oxyDrag", G_CALLBACK(dragged), w);
    webkit_user_content_manager_register_script_message_handler(content, "oxyDrag", world);
}

void oxy_webview_start_frame(Window *w, bool title_bar, bool transparent) {
    if (!title_bar) {
        // GTK then draws the frame itself, so the person can still resize the window at its edges.
        GtkWidget *nothing = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
        gtk_widget_set_visible(nothing, false);
        gtk_window_set_titlebar(GTK_WINDOW(w->window), nothing);
    }
    if (transparent) {
        webkit_web_view_set_background_color(w->view, &(GdkRGBA){0});
        GtkCssProvider *look = gtk_css_provider_new();
        gtk_css_provider_load_from_string(look, "window.oxy-transparent { background: none; }");
        gtk_style_context_add_provider_for_display(gdk_display_get_default(), GTK_STYLE_PROVIDER(look), GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
        g_object_unref(look);
        gtk_widget_add_css_class(w->window, "oxy-transparent");
    }
}
