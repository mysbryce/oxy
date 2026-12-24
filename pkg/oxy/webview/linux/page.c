// Finds what the window shows, a folder of files or a web address, and gives the page the files of the folder.
#include "webview.h"

// `app:web` is the folder `web` next to the program: a built app finds its page wherever it is started from.
static char *beside_program(const char *name) {
    char *program = g_file_read_link("/proc/self/exe", NULL);
    if (!program || !*name || strpbrk(name, "\\/:") || strcmp(name, "..") == 0) return g_free(program), NULL;
    char *folder = g_path_get_dirname(program), *out = g_build_filename(folder, name, NULL);
    g_free(program), g_free(folder);
    return out;
}

// Sets `app.folder` and `app.address`.
int32_t oxy_webview_find_page(const char *page) {
    if (!g_str_has_prefix(page, "http://") && !g_str_has_prefix(page, "https://")) {
        app.built = g_str_has_prefix(page, "app:");
        char *beside = app.built ? beside_program(page + 4) : g_strdup(page);
        if (!beside || !*beside) return g_free(beside), OXY_NO_PAGE;
        app.folder = g_canonicalize_filename(beside, NULL);
        char *index = g_build_filename(app.folder, "index.html", NULL);
        bool found = g_file_test(index, G_FILE_TEST_IS_REGULAR);
        g_free(beside), g_free(index);
        app.address = g_strdup("oxy://app.localhost/index.html");
        return found ? OXY_OK : OXY_NO_PAGE;
    }
    app.address = g_strdup(page);
    GUri *uri = g_uri_parse(page, G_URI_FLAGS_NONE, NULL);
    const char *host = uri ? g_uri_get_host(uri) : NULL;
    // Anyone on the network can change a plain http page, and this page may call the app's functions.
    bool local = host && (g_ascii_strcasecmp(host, "localhost") == 0 || strcmp(host, "127.0.0.1") == 0 || strcmp(host, "::1") == 0);
    int32_t result = !host || !*host ? OXY_NO_PAGE : local || g_str_has_prefix(page, "https://") ? OXY_OK : OXY_UNSAFE_PAGE;
    if (uri) g_uri_unref(uri);
    return result;
}

static void serve_file(WebKitURISchemeRequest *request, gpointer unused) {
    (void)unused;
    char *name = g_uri_unescape_string(webkit_uri_scheme_request_get_path(request), "/");
    char *path = name ? g_canonicalize_filename(name + strspn(name, "/"), app.folder) : NULL;
    size_t end = app.folder ? strlen(app.folder) : 0;
    GError *error = NULL;
    GFileInputStream *file = NULL;
    // `..` must not lead out of the folder.
    if (path && end && strncmp(path, app.folder, end) == 0 && path[end] == '/') {
        GFile *source = g_file_new_for_path(path);
        file = g_file_read(source, NULL, &error);
        g_object_unref(source);
    } else {
        error = g_error_new_literal(G_IO_ERROR, G_IO_ERROR_NOT_FOUND, "not in the app's folder");
    }
    if (file) {
        char *type = g_content_type_guess(path, NULL, 0, NULL), *mime = g_content_type_get_mime_type(type);
        // The view's own policy does not reach workers, so every file brings it.
        SoupMessageHeaders *headers = soup_message_headers_new(SOUP_MESSAGE_HEADERS_RESPONSE);
        soup_message_headers_append(headers, "Content-Security-Policy", app.policy);
        WebKitURISchemeResponse *response = webkit_uri_scheme_response_new(G_INPUT_STREAM(file), -1);
        webkit_uri_scheme_response_set_content_type(response, mime);
        webkit_uri_scheme_response_set_http_headers(response, headers);
        webkit_uri_scheme_request_finish_with_response(request, response);
        g_free(type), g_free(mime), g_object_unref(file), g_object_unref(response);
    } else {
        webkit_uri_scheme_request_finish_error(request, error);
        g_error_free(error);
    }
    g_free(name), g_free(path);
}

// WebKitGTK cannot answer for an https address, so the folder has its own scheme. Other websites may not read it.
void oxy_webview_serve_folder(WebKitWebContext *context) {
    webkit_web_context_register_uri_scheme(context, "oxy", serve_file, NULL, NULL);
    webkit_security_manager_register_uri_scheme_as_secure(webkit_web_context_get_security_manager(context), "oxy");
}
