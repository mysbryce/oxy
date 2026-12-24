// Reads a picture with GdkPixbuf, which every desktop with GTK has. It opens while the app runs, so that apps need no
// development package for it.
#include <dlfcn.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { MOST = 8192 }; // pixels in a row, or rows. Four bytes each make 256 MB of the largest picture

static struct {
    void *(*open)(const char *file, void **error);
    int (*width)(const void *), (*height)(const void *), (*row)(const void *), (*channels)(const void *);
    const uint8_t *(*pixels)(const void *);
    void (*unref)(void *);
} gdk;

static uint8_t *pixels; // of the last picture, until Blood takes them
static size_t size;

static bool start(void) {
    if (gdk.unref) return true;
    void *library = dlopen("libgdk_pixbuf-2.0.so.0", RTLD_NOW);
    if (!library) return false;
    *(void **)&gdk.open = dlsym(library, "gdk_pixbuf_new_from_file");
    *(void **)&gdk.width = dlsym(library, "gdk_pixbuf_get_width");
    *(void **)&gdk.height = dlsym(library, "gdk_pixbuf_get_height");
    *(void **)&gdk.row = dlsym(library, "gdk_pixbuf_get_rowstride");
    *(void **)&gdk.channels = dlsym(library, "gdk_pixbuf_get_n_channels");
    *(void **)&gdk.pixels = dlsym(library, "gdk_pixbuf_get_pixels");
    *(void **)&gdk.unref = dlsym(library, "g_object_unref"); // it is in GObject, which comes along
    return gdk.open && gdk.width && gdk.height && gdk.row && gdk.channels && gdk.pixels && gdk.unref;
}

// Returns the width times 65536 plus the height, or 0 when the file is not there or is not a picture.
int64_t oxy_native_open_picture(const uint8_t *file, size_t len) {
    free(pixels), pixels = NULL, size = 0;
    char *path = len && start() ? strndup((const char *)file, len) : NULL;
    void *picture = path ? gdk.open(path, NULL) : NULL;
    free(path);
    if (!picture) return 0;
    const int w = gdk.width(picture), h = gdk.height(picture), row = gdk.row(picture), channels = gdk.channels(picture);
    if (w > 0 && h > 0 && w <= MOST && h <= MOST && (channels == 3 || channels == 4)) {
        const uint8_t *from = gdk.pixels(picture);
        size = (size_t)w * (size_t)h * 4, pixels = malloc(size);
        for (int y = 0; pixels && y < h; y++) {
            for (int x = 0; x < w; x++) {
                const uint8_t *in = from + (ptrdiff_t)y * row + x * channels;
                uint8_t *out = pixels + ((size_t)y * (size_t)w + (size_t)x) * 4;
                out[0] = in[0], out[1] = in[1], out[2] = in[2], out[3] = channels == 4 ? in[3] : 255;
            }
        }
    }
    gdk.unref(picture);
    return pixels ? (int64_t)w * 65536 + h : 0;
}

void oxy_native_take_picture(uint8_t *out, size_t room) {
    if (pixels && room == size) memcpy(out, pixels, size);
    free(pixels), pixels = NULL;
}
