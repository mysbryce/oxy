// A window comes back as large as it was. GTK does not say where a window is, and Wayland does not let an app choose.
#include "webview.h"

// `window.ini` in the app's data folder, or `window-settings.ini` for the window `settings`.
static char *file_of(const Window *w) {
    char *name = w == app.first ? g_strdup("window.ini") : g_strdup_printf("window-%s.ini", w->id);
    char *file = g_build_filename(g_get_user_data_dir(), app.first->id, name, NULL);
    g_free(name);
    return file;
}

static gboolean on_close(GtkWindow *window, gpointer data) {
    const Window *w = data;
    int width = 0, height = 0;
    gtk_window_get_default_size(window, &width, &height); // the size now, or the one before it was maximized
    GKeyFile *saved = g_key_file_new();
    g_key_file_set_integer(saved, "window", "asked_width", w->width), g_key_file_set_integer(saved, "window", "asked_height", w->height);
    g_key_file_set_integer(saved, "window", "width", width), g_key_file_set_integer(saved, "window", "height", height);
    g_key_file_set_boolean(saved, "window", "maximized", gtk_window_is_maximized(window));
    char *file = file_of(w), *folder = g_path_get_dirname(file);
    g_mkdir_with_parents(folder, 0700);
    g_key_file_save_to_file(saved, file, NULL);
    g_free(folder), g_free(file), g_key_file_free(saved);
    return false;
}

// Gives the window its size from last time. A new size in the app's code wins over an old one.
void oxy_webview_place(Window *w) {
    GtkWindow *window = GTK_WINDOW(w->window);
    char *file = file_of(w);
    GKeyFile *saved = g_key_file_new();
    if (gtk_window_get_resizable(window) && g_key_file_load_from_file(saved, file, G_KEY_FILE_NONE, NULL) && g_key_file_get_integer(saved, "window", "asked_width", NULL) == w->width && g_key_file_get_integer(saved, "window", "asked_height", NULL) == w->height) {
        int width = g_key_file_get_integer(saved, "window", "width", NULL), height = g_key_file_get_integer(saved, "window", "height", NULL);
        if (width > 0 && height > 0) gtk_window_set_default_size(window, width, height);
        if (g_key_file_get_boolean(saved, "window", "maximized", NULL)) gtk_window_maximize(window);
    }
    g_key_file_free(saved), g_free(file);
    g_signal_connect(window, "close-request", G_CALLBACK(on_close), w);
}
