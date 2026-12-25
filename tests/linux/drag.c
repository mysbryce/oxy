// A window that gives the files in its arguments to whatever the mouse lets go on, as a file manager does.
#include <gtk/gtk.h>

static GdkContentProvider *files(GtkDragSource *source, double x, double y, gpointer list) { return gdk_content_provider_new_typed(GDK_TYPE_FILE_LIST, list); }

int main(int n, char **all) {
    gtk_init();
    GSList *list = NULL;
    for (int i = n - 1; i > 0; i--) list = g_slist_prepend(list, g_file_new_for_path(all[i]));
    GtkWidget *window = gtk_window_new(), *label = gtk_label_new("files");
    GtkDragSource *source = gtk_drag_source_new();
    g_signal_connect(source, "prepare", G_CALLBACK(files), gdk_file_list_new_from_list(list));
    gtk_widget_add_controller(label, GTK_EVENT_CONTROLLER(source));
    gtk_window_set_title(GTK_WINDOW(window), "oxy-drag");
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 160);
    gtk_window_set_child(GTK_WINDOW(window), label);
    gtk_window_present(GTK_WINDOW(window));
    for (;;) g_main_context_iteration(NULL, TRUE);
}
