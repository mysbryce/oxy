// The window comes back as large as it was. GTK does not say where a window is, and Wayland does not let an app choose.
#include "webview.h"

static char *file;
static int asked_width, asked_height;

static gboolean on_close(GtkWindow *window, gpointer unused) {
    (void)unused;
    int width = 0, height = 0;
    gtk_window_get_default_size(window, &width, &height); // the size now, or the one before it was maximized
    GKeyFile *saved = g_key_file_new();
    g_key_file_set_integer(saved, "window", "asked_width", asked_width), g_key_file_set_integer(saved, "window", "asked_height", asked_height);
    g_key_file_set_integer(saved, "window", "width", width), g_key_file_set_integer(saved, "window", "height", height);
    g_key_file_set_boolean(saved, "window", "maximized", gtk_window_is_maximized(window));
    char *folder = g_path_get_dirname(file);
    g_mkdir_with_parents(folder, 0700);
    g_key_file_save_to_file(saved, file, NULL);
    g_free(folder), g_key_file_free(saved);
    return false;
}

// Gives the window its size from last time. A new size in the app's code wins over an old one.
void oxy_webview_place(const char *id, int width, int height) {
    GtkWindow *window = GTK_WINDOW(app.window);
    g_free(file);
    file = g_build_filename(g_get_user_data_dir(), id, "window.ini", NULL);
    asked_width = width, asked_height = height;
    GKeyFile *saved = g_key_file_new();
    if (g_key_file_load_from_file(saved, file, G_KEY_FILE_NONE, NULL) && g_key_file_get_integer(saved, "window", "asked_width", NULL) == width && g_key_file_get_integer(saved, "window", "asked_height", NULL) == height) {
        int w = g_key_file_get_integer(saved, "window", "width", NULL), h = g_key_file_get_integer(saved, "window", "height", NULL);
        if (w > 0 && h > 0) gtk_window_set_default_size(window, w, h);
        if (g_key_file_get_boolean(saved, "window", "maximized", NULL)) gtk_window_maximize(window);
    }
    g_key_file_free(saved);
    g_signal_connect(window, "close-request", G_CALLBACK(on_close), NULL);
}
