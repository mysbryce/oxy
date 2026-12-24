// Passwords and tokens, in the keyring of the desktop, such as GNOME Keyring or KWallet. The keyring can ask the person for
// its password first. Until they answer, this keeps the window alive, as `dialog.c` does.
#include "../answer.h"
#include <dlfcn.h>
#include <gio/gio.h>
#include <string.h>

// From libsecret 0.21, https://gnome.pages.gitlab.gnome.org/libsecret. It opens while the app runs, so that apps need no
// development package for it. WebKitGTK brings the library along.
typedef struct SecretSchema {
    const char *name;
    int flags;
    struct { const char *name; int type; } attributes[32];
    int reserved;
    void *more[7];
} SecretSchema;

static struct {
    void (*store)(const SecretSchema *, GHashTable *, const char *, const char *, const char *, GCancellable *, GAsyncReadyCallback, void *);
    gboolean (*store_finish)(GAsyncResult *, GError **);
    void (*lookup)(const SecretSchema *, GHashTable *, GCancellable *, GAsyncReadyCallback, void *);
    char *(*lookup_finish)(GAsyncResult *, GError **);
    void (*clear)(const SecretSchema *, GHashTable *, GCancellable *, GAsyncReadyCallback, void *);
    gboolean (*clear_finish)(GAsyncResult *, GError **);
    void (*free)(char *); // clears the memory first
} keyring;

static const SecretSchema SCHEMA = {.name = "oxy.secret", .attributes = {{"app", 0}, {"name", 0}}};

static bool open_library(void) {
    if (keyring.free) return true;
    void *library = dlopen("libsecret-1.so.0", RTLD_NOW);
    if (!library) return false;
    *(void **)&keyring.store = dlsym(library, "secret_password_storev");
    *(void **)&keyring.store_finish = dlsym(library, "secret_password_store_finish");
    *(void **)&keyring.lookup = dlsym(library, "secret_password_lookupv");
    *(void **)&keyring.lookup_finish = dlsym(library, "secret_password_lookup_finish");
    *(void **)&keyring.clear = dlsym(library, "secret_password_clearv");
    *(void **)&keyring.clear_finish = dlsym(library, "secret_password_clear_finish");
    if (!keyring.store || !keyring.store_finish || !keyring.lookup || !keyring.lookup_finish || !keyring.clear || !keyring.clear_finish) return false;
    *(void **)&keyring.free = dlsym(library, "secret_password_free");
    return keyring.free;
}

static GHashTable *attributes(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    GHashTable *out = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, g_free);
    g_hash_table_insert(out, "app", g_strndup((const char *)id, id_len));
    g_hash_table_insert(out, "name", g_strndup((const char *)name, name_len));
    return out;
}

// Under `oxy test`, secrets are only in the memory of the test. So they need no keyring, and nothing of them is left.
static GHashTable *of_test(void) {
    static GHashTable *all;
    if (!all && g_getenv("OXY_TEST")) all = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
    return all;
}

static char *key_of(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    return g_strdup_printf("%.*s/%.*s", (int)id_len, (const char *)id, (int)name_len, (const char *)name);
}

static void answered(GObject *unused, GAsyncResult *result, gpointer to) {
    (void)unused;
    *(GAsyncResult **)to = g_object_ref(result);
}

static void wait_for(GAsyncResult **result) {
    while (!*result) g_main_context_iteration(NULL, true);
}

// 0 without an error, 1 when the person or the keyring refused, or -1 when there is no keyring.
static int32_t code_of(GError *error) {
    int32_t code = !error ? 0 : g_strcmp0(g_quark_to_string(error->domain), "secret-error") == 0 || g_error_matches(error, G_IO_ERROR, G_IO_ERROR_CANCELLED) ? 1 : -1;
    g_clear_error(&error);
    return code;
}

int32_t oxy_desktop_save_secret(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *name, size_t name_len, const uint8_t *text, size_t len) {
    if (of_test()) return g_hash_table_replace(of_test(), key_of(id, id_len, name, name_len), g_strndup((const char *)text, len)), 0;
    if (!open_library()) return -1;
    GHashTable *which = attributes(id, id_len, name, name_len);
    // What the person sees in the keyring's own window.
    char *label = g_strdup_printf("%.*s: %.*s", (int)title_len, (const char *)title, (int)name_len, (const char *)name), *secret = g_strndup((const char *)text, len);
    GAsyncResult *result = NULL;
    GError *error = NULL;
    keyring.store(&SCHEMA, which, "default", label, secret, NULL, answered, &result);
    wait_for(&result);
    gboolean good = keyring.store_finish(result, &error);
    keyring.free(secret);
    g_object_unref(result), g_hash_table_unref(which), g_free(label);
    int32_t code = code_of(error);
    return good ? 0 : code ? code : 1;
}

// The length of the secret, -1 when there is none, -2 when the keyring refused, or -3 when there is no keyring.
int64_t oxy_desktop_load_secret(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    if (of_test()) {
        char *key = key_of(id, id_len, name, name_len), *kept = g_hash_table_lookup(of_test(), key);
        g_free(key);
        return kept ? oxy_desktop_keep(strdup(kept)) : -1;
    }
    if (!open_library()) return -3;
    GHashTable *which = attributes(id, id_len, name, name_len);
    GAsyncResult *result = NULL;
    GError *error = NULL;
    keyring.lookup(&SCHEMA, which, NULL, answered, &result);
    wait_for(&result);
    char *secret = keyring.lookup_finish(result, &error);
    g_object_unref(result), g_hash_table_unref(which);
    int32_t code = code_of(error);
    int64_t found = secret ? oxy_desktop_keep(strdup(secret)) : code == 0 ? -1 : code == 1 ? -2 : -3;
    if (secret) keyring.free(secret);
    return found;
}

// Returns 0, also when there is no such secret.
int32_t oxy_desktop_delete_secret(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    if (of_test()) {
        char *key = key_of(id, id_len, name, name_len);
        g_hash_table_remove(of_test(), key), g_free(key);
        return 0;
    }
    if (!open_library()) return -1;
    GHashTable *which = attributes(id, id_len, name, name_len);
    GAsyncResult *result = NULL;
    GError *error = NULL;
    keyring.clear(&SCHEMA, which, NULL, answered, &result);
    wait_for(&result);
    keyring.clear_finish(result, &error);
    g_object_unref(result), g_hash_table_unref(which);
    return code_of(error);
}
