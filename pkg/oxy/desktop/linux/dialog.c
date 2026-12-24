// File dialogs, with GTK 4.10 or newer. It also works for an app that has no GTK window.
#include "../answer.h"
#include <gtk/gtk.h>
#include <string.h>

GtkWindow *oxy_desktop_window(void); // in `window.c`

typedef struct Choice {
    int32_t kind;
    bool done;
    GFile *file;
    GError *error;
} Choice;

static void chosen(GObject *source, GAsyncResult *result, gpointer data) {
    Choice *choice = data;
    GtkFileDialog *dialog = GTK_FILE_DIALOG(source);
    choice->file = choice->kind == OXY_OPEN_FOLDER ? gtk_file_dialog_select_folder_finish(dialog, result, &choice->error)
        : choice->kind == OXY_SAVE_FILE ? gtk_file_dialog_save_finish(dialog, result, &choice->error)
        : gtk_file_dialog_open_finish(dialog, result, &choice->error);
    choice->done = true;
}

static void show_only(GtkFileDialog *dialog, const char *extensions) {
    GtkFileFilter *filter = gtk_file_filter_new();
    char **all = g_strsplit(extensions, ";", -1), *name = g_strjoinv(", ", all);
    for (char **one = all; *one; one++) gtk_file_filter_add_suffix(filter, *one);
    gtk_file_filter_set_name(filter, name);
    GListStore *filters = g_list_store_new(GTK_TYPE_FILE_FILTER);
    g_list_store_append(filters, filter);
    gtk_file_dialog_set_filters(dialog, G_LIST_MODEL(filters));
    gtk_file_dialog_set_default_filter(dialog, filter);
    g_strfreev(all), g_free(name), g_object_unref(filter), g_object_unref(filters);
}

// Returns the length of the path, 0 when the person cancels, or -1 after an error.
int64_t oxy_desktop_choose(int32_t kind, const uint8_t *title, size_t title_len, const uint8_t *name, size_t name_len, const uint8_t *extensions, size_t extensions_len) {
    if (oxy_desktop_nobody_answers()) return 0;
    if (!gtk_init_check()) return -1;
    char *words = g_strndup((const char *)title, title_len), *start = g_strndup((const char *)name, name_len), *endings = g_strndup((const char *)extensions, extensions_len);
    GtkFileDialog *dialog = gtk_file_dialog_new();
    if (*words) gtk_file_dialog_set_title(dialog, words);
    if (*start && kind == OXY_SAVE_FILE) gtk_file_dialog_set_initial_name(dialog, start);
    if (*endings && kind != OXY_OPEN_FOLDER) show_only(dialog, endings);

    // The app's window, when GTK made it. The dialog belongs to it, so the person cannot use the app until they answer.
    GtkWindow *owner = oxy_desktop_window();
    Choice choice = {.kind = kind};
    if (kind == OXY_OPEN_FOLDER) gtk_file_dialog_select_folder(dialog, owner, NULL, chosen, &choice);
    else if (kind == OXY_SAVE_FILE) gtk_file_dialog_save(dialog, owner, NULL, chosen, &choice);
    else gtk_file_dialog_open(dialog, owner, NULL, chosen, &choice);
    while (!choice.done) g_main_context_iteration(NULL, true);

    int64_t result = -1;
    if (choice.file) {
        char *path = g_file_get_path(choice.file);
        // Blood's text is UTF-8. A file name on Linux can be any bytes.
        if (path && g_utf8_validate(path, -1, NULL)) result = oxy_desktop_keep(strdup(path));
        g_free(path), g_object_unref(choice.file);
    } else if (g_error_matches(choice.error, GTK_DIALOG_ERROR, GTK_DIALOG_ERROR_DISMISSED)) {
        result = 0;
    }
    g_clear_error(&choice.error);
    if (owner) g_object_unref(owner);
    g_object_unref(dialog), g_free(words), g_free(start), g_free(endings);
    return result;
}
