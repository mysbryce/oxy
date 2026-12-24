// Reads the list of new versions, and loads and installs one, on a thread of its own. It tells `update.blood` with events:
// `r` and the text that it read, `p` and a percentage, `d` when the new version is installed, `f` and what went wrong.
#include <dlfcn.h>
#include <gio/gio.h>
#include <glib/gstdio.h>
#include <stdint.h>
#include <string.h>

// From the package `oxy`.
void oxy_window_add_message(const uint8_t *json, size_t len);
char *oxy_window_fill(const char *before, const char *text, const char *after);

enum { MOST_TEXT = 64 * 1024 };

typedef struct { char *url, *name, *hash, *before, *after; } Job;
static bool busy; // only for the thread of the windows

#ifdef __aarch64__
uint32_t oxy_update_system(void) { return 3; }
#else
uint32_t oxy_update_system(void) { return 2; }
#endif

static gboolean deliver(void *json) {
    oxy_window_add_message(json, strlen(json));
    return G_SOURCE_REMOVE;
}

static void tell(const Job *job, char kind, const char *text) {
    g_autofree char *event = g_strdup_printf("%c%s", kind, text);
    g_idle_add_full(G_PRIORITY_DEFAULT, deliver, oxy_window_fill(job->before, event, job->after), free);
}

static gboolean end(void *data) {
    Job *job = data;
    busy = false;
    g_free(job->url), g_free(job->name), g_free(job->hash), g_free(job->before), g_free(job->after), g_free(job);
    return G_SOURCE_REMOVE;
}

// WebKitGTK brings `libsoup`. It is opened only here, so that apps need no other package to build.
static struct {
    void *(*session)(void);
    void *(*message)(const char *method, const char *url);
    GInputStream *(*send)(void *session, void *message, GCancellable *stop, GError **error);
    unsigned (*status)(void *message);
    void *(*headers)(void *message);
    int64_t (*length)(void *headers);
} soup;

static bool open_soup(void) {
    void *lib = dlopen("libsoup-3.0.so.0", RTLD_NOW);
    if (!lib) return false;
    *(void **)&soup.session = dlsym(lib, "soup_session_new"), *(void **)&soup.message = dlsym(lib, "soup_message_new");
    *(void **)&soup.send = dlsym(lib, "soup_session_send"), *(void **)&soup.status = dlsym(lib, "soup_message_get_status");
    *(void **)&soup.headers = dlsym(lib, "soup_message_get_response_headers"), *(void **)&soup.length = dlsym(lib, "soup_message_headers_get_content_length");
    return soup.session && soup.message && soup.send && soup.status && soup.headers && soup.length;
}

// `http` is only for tests on this computer.
static bool is_allowed(const char *url) {
    return g_str_has_prefix(url, "https://") || g_str_has_prefix(url, "http://localhost:") || g_str_has_prefix(url, "http://127.0.0.1:");
}

// Gives every piece of an answer to `take`, and how long it will be, or 0. False from there stops it.
static bool read_all(const char *url, bool (*take)(void *own, const uint8_t *data, size_t len, uint64_t total), void *own) {
    if (!is_allowed(url) || !open_soup()) return false;
    g_autoptr(GMainContext) loop = g_main_context_new(); // `libsoup` wants one for each thread
    g_main_context_push_thread_default(loop);
    bool good = false;
    {
        g_autoptr(GObject) session = soup.session();
        g_autoptr(GObject) message = soup.message("GET", url);
        g_autoptr(GInputStream) in = message ? soup.send(session, message, NULL, NULL) : NULL;
        g_autofree uint8_t *data = g_malloc(MOST_TEXT);
        uint64_t total = in ? (uint64_t)soup.length(soup.headers(message)) : 0;
        gssize len = in && soup.status(message) == 200 ? 1 : -1;
        while (len > 0 && (len = g_input_stream_read(in, data, MOST_TEXT, NULL, NULL)) > 0) if (!take(own, data, (size_t)len, total)) len = -1;
        good = !len;
    }
    g_main_context_pop_thread_default(loop);
    return good;
}

static bool take_text(void *own, const uint8_t *data, size_t len, uint64_t total) {
    (void)total;
    GString *text = own;
    if (text->len + len > MOST_TEXT) return false;
    return g_string_append_len(text, (const char *)data, (gssize)len), true;
}

static void *read_text(void *data) {
    Job *job = data;
    GString *text = g_string_new(NULL);
    bool good = read_all(job->url, take_text, text) && g_utf8_validate(text->str, (gssize)text->len, NULL);
    tell(job, good ? 'r' : 'f', good ? text->str : "The list of new versions cannot be read.");
    g_string_free(text, TRUE);
    g_idle_add(end, job);
    return NULL;
}

typedef struct { const Job *job; FILE *file; GChecksum *sum; uint64_t done; int percent; } Download;

static bool take_file(void *own, const uint8_t *data, size_t len, uint64_t total) {
    Download *d = own;
    if (fwrite(data, 1, len, d->file) != len) return false;
    g_checksum_update(d->sum, data, (gssize)len);
    d->done += len;
    int percent = total ? (int)(MIN(d->done, total) * 100 / total) : 0;
    if (percent > d->percent) {
        char text[8];
        g_snprintf(text, sizeof text, "%d", d->percent = percent);
        tell(d->job, 'p', text);
    }
    return true;
}

// The system asks for the password. Nothing of the app runs with more rights.
static const char *install(const char *path) {
    int status = 0;
    char *line[] = {"pkexec", "dpkg", "-i", (char *)path, NULL};
    bool ran = g_spawn_sync(NULL, line, NULL, G_SPAWN_SEARCH_PATH | G_SPAWN_STDOUT_TO_DEV_NULL, NULL, NULL, NULL, NULL, &status, NULL);
    return ran && g_spawn_check_wait_status(status, NULL) ? NULL : "The new version was not installed.";
}

static void *load_file(void *data) {
    Job *job = data;
    g_autofree char *folder = g_dir_make_tmp("oxy-update-XXXXXX", NULL);
    g_autofree char *path = folder ? g_build_filename(folder, job->name, NULL) : NULL;
    Download d = {.job = job, .file = path ? g_fopen(path, "wbx") : NULL, .sum = g_checksum_new(G_CHECKSUM_SHA256)};
    const char *why = "The new version cannot be saved. Is the disk full?";
    if (d.file) {
        bool good = read_all(job->url, take_file, &d);
        if (fclose(d.file)) good = false;
        why = !good ? "The new version cannot be loaded." : strcmp(g_checksum_get_string(d.sum), job->hash) ? "The new version is not the file that the developer signed." : install(path);
        g_unlink(path);
    }
    if (folder) g_rmdir(folder);
    g_checksum_free(d.sum);
    tell(job, why ? 'f' : 'd', why ? why : "");
    g_idle_add(end, job);
    return NULL;
}

static Job *prepare(const uint8_t *url, size_t url_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    if (busy) return NULL; // one thing at a time
    busy = true;
    Job *job = g_new0(Job, 1);
    job->url = g_strndup((const char *)url, url_len), job->before = g_strndup((const char *)before, before_len), job->after = g_strndup((const char *)after, after_len);
    return job;
}

void oxy_update_read(const uint8_t *url, size_t url_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    Job *job = prepare(url, url_len, before, before_len, after, after_len);
    if (job) g_thread_unref(g_thread_new("oxy-update", read_text, job));
}

// The name is part of what the developer signed, but it still may not lead to another folder.
static bool is_name(const char *name) {
    return g_str_has_suffix(name, ".deb") && name[0] != '-' && name[0] != '.' && strspn(name, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.") == strlen(name);
}

void oxy_update_load(const uint8_t *url, size_t url_len, const uint8_t *name, size_t name_len, const uint8_t *hash, size_t hash_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    Job *job = prepare(url, url_len, before, before_len, after, after_len);
    if (!job) return;
    job->name = g_strndup((const char *)name, name_len), job->hash = g_strndup((const char *)hash, hash_len);
    if (is_name(job->name)) { g_thread_unref(g_thread_new("oxy-update", load_file, job)); return; }
    tell(job, 'f', "The new version has a name that is not allowed.");
    end(job);
}
