// Text on the clipboard. The app gives the text to other programs itself, so it is gone after the app closes.
#include "../answer.h"
#include <gtk/gtk.h>
#include <string.h>

typedef struct Reading {
    bool done;
    char *text;
} Reading;

static void on_text(GObject *clipboard, GAsyncResult *result, gpointer data) {
    Reading *reading = data;
    reading->text = gdk_clipboard_read_text_finish(GDK_CLIPBOARD(clipboard), result, NULL);
    reading->done = true;
}

static gboolean on_late(gpointer cancel) {
    g_cancellable_cancel(cancel);
    return G_SOURCE_REMOVE;
}

int32_t oxy_desktop_write_clipboard(const uint8_t *text, size_t len) {
    if (!gtk_init_check()) return 1;
    char *copy = g_strndup((const char *)text, len);
    gdk_clipboard_set_text(gdk_display_get_clipboard(gdk_display_get_default()), copy);
    g_free(copy);
    return 0;
}

// The length of the text, 0 when the clipboard has none, or -1 without a screen. The program that has the text gets two
// seconds to give it.
int64_t oxy_desktop_read_clipboard(void) {
    if (!gtk_init_check()) return -1;
    Reading reading = {0};
    GCancellable *cancel = g_cancellable_new();
    guint timer = g_timeout_add_seconds_full(G_PRIORITY_DEFAULT, 2, on_late, g_object_ref(cancel), g_object_unref);
    gdk_clipboard_read_text_async(gdk_display_get_clipboard(gdk_display_get_default()), cancel, on_text, &reading);
    while (!reading.done) g_main_context_iteration(NULL, true);
    if (!g_cancellable_is_cancelled(cancel)) g_source_remove(timer);
    g_object_unref(cancel);
    char *text = reading.text ? strdup(reading.text) : NULL;
    g_free(reading.text);
    return text ? oxy_desktop_keep(text) : 0;
}
