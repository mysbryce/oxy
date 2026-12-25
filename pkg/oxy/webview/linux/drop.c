// Files that somebody drops on the window. GTK gives them to us before the page, which would not learn where they are.
#include "webview.h"

// From the package `oxy`.
bool oxy_window_has_files(void);
void oxy_window_add_file(const char *path);

// Only from another program: what somebody drags inside the page stays with the page.
// shortcut: a link from a browser goes here too and is lost, look into what it offers when an app needs both
static gboolean is_for_us(GtkDropTarget *target, GdkDrop *drop, gpointer unused) {
    (void)target, (void)unused;
    return !gdk_drop_get_drag(drop) && gdk_content_formats_contain_mime_type(gdk_drop_get_formats(drop), "text/uri-list");
}

static gboolean dropped(GtkDropTarget *target, const GValue *value, double x, double y, gpointer unused) {
    (void)target, (void)x, (void)y, (void)unused;
    bool any = false;
    for (GSList *at = g_value_get_boxed(value); at; at = at->next) { // a GdkFileList
        char *path = g_file_get_path(at->data);
        if (path) any = true, oxy_window_add_file(path);
        g_free(path);
    }
    return any;
}

void oxy_webview_start_drops(Window *w) {
    if (!oxy_window_has_files()) return;
    GtkDropTarget *target = gtk_drop_target_new(GDK_TYPE_FILE_LIST, GDK_ACTION_COPY);
    gtk_event_controller_set_propagation_phase(GTK_EVENT_CONTROLLER(target), GTK_PHASE_CAPTURE);
    g_signal_connect(target, "accept", G_CALLBACK(is_for_us), NULL);
    g_signal_connect(target, "drop", G_CALLBACK(dropped), NULL);
    gtk_widget_add_controller(w->window, GTK_EVENT_CONTROLLER(target));
}
