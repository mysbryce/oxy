// Reads the list of new versions, and loads the installer of one, on a thread of its own.
#include "../update.h"
#include <bcrypt.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdio.h>

// From the package `oxy`.
void oxy_window_send(const char *json);
char *oxy_window_fill(const char *before, const char *text, const char *after);

enum { MOST_TEXT = 64 * 1024 };

static struct {
    HANDLE thread;
    char *before, *after;  // the message around an event
    wchar_t url[2048], name[128];
    char hash[65];
    char text[MOST_TEXT + 1];
    size_t len;
    wchar_t path[MAX_PATH * 2];
    HANDLE file;
    BCRYPT_HASH_HANDLE sum;
    uint64_t done;
    int percent;
} job;

wchar_t oxy_update_file[MAX_PATH * 2];

uint32_t oxy_update_system(void) { return 1; }

void oxy_update_tell(char kind, const char *text) {
    size_t len = strlen(text);
    char *event = malloc(len + 2);
    if (!event) return;
    event[0] = kind;
    memcpy(event + 1, text, len + 1);
    char *json = oxy_window_fill(job.before, event, job.after);
    if (json) oxy_window_send(json);
    free(json), free(event);
}

// One folder in `%TEMP%` for each app. The installer is still in it after an update, until the app looks for the next one.
static bool clean_folder(wchar_t *folder, DWORD room) {
    wchar_t temp[MAX_PATH], own[MAX_PATH * 2], list[MAX_PATH + 1] = {0}; // the list ends with two zeros
    DWORD n = GetModuleFileNameW(NULL, own, ARRAYSIZE(own));
    const wchar_t *program = n && n < ARRAYSIZE(own) ? wcsrchr(own, L'\\') : NULL;
    if (!program || !GetTempPathW(ARRAYSIZE(temp), temp) || _snwprintf_s(folder, room, _TRUNCATE, L"%lsoxy-update-%ls", temp, program + 1) < 0) return false;
    wcscpy_s(list, MAX_PATH, folder);
    SHFILEOPSTRUCTW work = {.wFunc = FO_DELETE, .pFrom = list, .fFlags = FOF_NO_UI};
    return GetFileAttributesW(folder) == INVALID_FILE_ATTRIBUTES || !SHFileOperationW(&work);
}

static bool take_text(void *own, const uint8_t *data, DWORD len, uint64_t total) {
    (void)own, (void)total;
    if (job.len + len > MOST_TEXT) return false;
    memcpy(job.text + job.len, data, len);
    job.len += len;
    return true;
}

static DWORD WINAPI read_text(void *unused) {
    (void)unused;
    wchar_t folder[MAX_PATH];
    if (!oxy_update_file[0]) clean_folder(folder, ARRAYSIZE(folder));
    job.len = 0;
    bool good = oxy_update_http(job.url, take_text, NULL);
    job.text[job.len] = 0;
    oxy_update_tell(good ? 'r' : 'f', good ? job.text : "The list of new versions cannot be read.");
    return 0;
}

static bool take_file(void *own, const uint8_t *data, DWORD len, uint64_t total) {
    (void)own;
    DWORD written = 0;
    if (!WriteFile(job.file, data, len, &written, NULL) || written != len || BCryptHashData(job.sum, (PUCHAR)data, len, 0)) return false;
    job.done += len;
    int percent = total ? (int)(min(job.done, total) * 100 / total) : 0;
    if (percent > job.percent) {
        char text[8];
        snprintf(text, sizeof text, "%d", job.percent = percent);
        oxy_update_tell('p', text);
    }
    return true;
}

static bool make_file(void) {
    wchar_t folder[MAX_PATH];
    if (!clean_folder(folder, ARRAYSIZE(folder)) || !CreateDirectoryW(folder, NULL)) return false;
    if (swprintf_s(job.path, ARRAYSIZE(job.path), L"%ls\\%ls", folder, job.name) < 0) return false;
    job.file = CreateFileW(job.path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
    return job.file != INVALID_HANDLE_VALUE;
}

static DWORD WINAPI load_file(void *unused) {
    (void)unused;
    uint8_t sum[32];
    char hex[65] = "";
    const char *why = "The new version cannot be saved. Is the disk full?";
    job.done = 0, job.percent = 0;
    if (make_file()) {
        BCRYPT_ALG_HANDLE kind = NULL;
        bool good = !BCryptOpenAlgorithmProvider(&kind, BCRYPT_SHA256_ALGORITHM, NULL, 0) && !BCryptCreateHash(kind, &job.sum, NULL, 0, NULL, 0, 0);
        why = "The new version cannot be loaded.";
        good = good && oxy_update_http(job.url, take_file, NULL) && !BCryptFinishHash(job.sum, sum, sizeof sum, 0);
        CloseHandle(job.file);
        if (job.sum) BCryptDestroyHash(job.sum), job.sum = NULL;
        if (kind) BCryptCloseAlgorithmProvider(kind, 0);
        for (int i = 0; good && i < 32; i++) snprintf(hex + i * 2, 3, "%02x", sum[i]);
        if (good && !strcmp(hex, job.hash)) {
            wcscpy_s(oxy_update_file, ARRAYSIZE(oxy_update_file), job.path); // only now, because a page could send `d` too
            oxy_update_tell('d', "");
            return 0;
        }
        if (good) why = "The new version is not the file that the developer signed.";
        DeleteFileW(job.path);
    }
    oxy_update_tell('f', why);
    return 0;
}

static char *copy(const uint8_t *text, size_t len) {
    char *out = calloc(len + 1, 1);
    if (out) memcpy(out, text, len);
    return out;
}

static bool prepare(const uint8_t *url, size_t url_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    if (job.thread && WaitForSingleObject(job.thread, 0) != WAIT_OBJECT_0) return false; // one thing at a time
    if (job.thread) CloseHandle(job.thread), job.thread = NULL;
    free(job.before), free(job.after);
    job.before = copy(before, before_len), job.after = copy(after, after_len);
    int n = MultiByteToWideChar(CP_UTF8, 0, (const char *)url, (int)url_len, job.url, ARRAYSIZE(job.url) - 1);
    job.url[n] = 0;
    return job.before && job.after;
}

void oxy_update_read(const uint8_t *url, size_t url_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    if (prepare(url, url_len, before, before_len, after, after_len)) job.thread = CreateThread(NULL, 0, read_text, NULL, 0, NULL);
}

// The name is part of what the developer signed, but it still may not lead to another folder.
void oxy_update_load(const uint8_t *url, size_t url_len, const uint8_t *name, size_t name_len, const uint8_t *hash, size_t hash_len, const uint8_t *before, size_t before_len, const uint8_t *after, size_t after_len) {
    if (!prepare(url, url_len, before, before_len, after, after_len)) return;
    bool good = name_len > 4 && name_len < ARRAYSIZE(job.name) && hash_len == 64 && !_strnicmp((const char *)name + name_len - 4, ".exe", 4);
    for (size_t i = 0; good && i < name_len; i++) {
        char c = (char)name[i];
        good = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.';
        job.name[i] = (wchar_t)c;
    }
    if (!good) { oxy_update_tell('f', "The new version has a name that is not allowed."); return; }
    job.name[name_len] = 0;
    memcpy(job.hash, hash, 64);
    job.thread = CreateThread(NULL, 0, load_file, NULL, 0, NULL);
}
