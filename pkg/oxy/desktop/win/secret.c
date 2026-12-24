// Passwords and tokens. Windows encrypts them with a key that only this person's account has, and the result is a file in
// the app's data folder. Its own list of passwords would take at most 2560 bytes, which is too short for some tokens.
#include "../answer.h"
#include "../data.h"
#include "desktop.h"
#include <wincrypt.h>

int32_t oxy_desktop_delete_data(const char *id, const char *name); // in `data.c`

typedef struct Place {
    char *app, *file; // `file` also goes into the encryption, so that one secret cannot take the place of another
} Place;

static bool find(Place *p, const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    size_t room = name_len + sizeof "secret-.bin";
    p->app = oxy_desktop_to_text(id, id_len), p->file = calloc(room, 1);
    return p->app && p->file && snprintf(p->file, room, "secret-%.*s.bin", (int)name_len, (const char *)name) > 0;
}

static void forget(Place *p) { free(p->app), free(p->file); }

// Returns 0 or an error code.
int32_t oxy_desktop_save_secret(const uint8_t *id, size_t id_len, const uint8_t *title, size_t title_len, const uint8_t *name, size_t name_len, const uint8_t *text, size_t len) {
    (void)title, (void)title_len;
    Place p;
    DATA_BLOB out = {0};
    int32_t code = ERROR_NOT_ENOUGH_MEMORY;
    if (find(&p, id, id_len, name, name_len)) {
        DATA_BLOB in = {(DWORD)len, (BYTE *)text}, salt = {(DWORD)strlen(p.file), (BYTE *)p.file};
        if (len > MAXDWORD || !CryptProtectData(&in, NULL, &salt, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &out)) code = (int32_t)GetLastError();
        else code = oxy_desktop_write_data(p.app, p.file, out.pbData, out.cbData) ? 0 : ERROR_WRITE_FAULT;
    }
    LocalFree(out.pbData);
    forget(&p);
    return code;
}

// The length of the secret, -1 when there is none, or -2 when Windows cannot read it, such as after a move to another computer.
int64_t oxy_desktop_load_secret(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    Place p;
    DATA_BLOB out = {0};
    size_t len = 0;
    char *data = find(&p, id, id_len, name, name_len) ? oxy_desktop_read_data(p.app, p.file, &len) : NULL, *text = NULL;
    if (data) {
        DATA_BLOB in = {(DWORD)len, (BYTE *)data}, salt = {(DWORD)strlen(p.file), (BYTE *)p.file};
        if (CryptUnprotectData(&in, NULL, &salt, NULL, NULL, CRYPTPROTECT_UI_FORBIDDEN, &out)) text = oxy_desktop_to_text(out.pbData, out.cbData);
    }
    if (out.pbData) SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    forget(&p);
    int64_t result = text ? oxy_desktop_keep(text) : data ? -2 : -1;
    free(data);
    return result;
}

// Returns 0, also when there is no such secret, or an error code.
int32_t oxy_desktop_delete_secret(const uint8_t *id, size_t id_len, const uint8_t *name, size_t name_len) {
    Place p;
    int32_t code = find(&p, id, id_len, name, name_len) ? oxy_desktop_delete_data(p.app, p.file) : ERROR_NOT_ENOUGH_MEMORY;
    forget(&p);
    return code;
}
