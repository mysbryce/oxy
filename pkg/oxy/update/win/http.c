// Reads an address, with the proxy and the certificates that Windows knows.
#include "../update.h"
#include <winhttp.h>
#include <stdlib.h>

// `http` is only for tests on this computer. WinHTTP itself never follows a redirect from `https` to `http`.
static bool is_allowed(const URL_COMPONENTSW *at, const wchar_t *host) {
    return at->nScheme == INTERNET_SCHEME_HTTPS || !wcscmp(host, L"localhost") || !wcscmp(host, L"127.0.0.1");
}

static bool read_all(HINTERNET request, Take take, void *own) {
    DWORD status = 0, size = sizeof status, len = 0;
    wchar_t length[32] = L"";
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &status, &size, NULL) || status != 200) return false;
    size = sizeof length;
    WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_LENGTH, NULL, length, &size, NULL);
    static uint8_t data[64 * 1024];
    while (WinHttpReadData(request, data, sizeof data, &len)) {
        if (!len) return true;
        if (!take(own, data, len, _wcstoui64(length, NULL, 10))) return false;
    }
    return false;
}

bool oxy_update_http(const wchar_t *url, Take take, void *own) {
    wchar_t host[256], path[2048];
    URL_COMPONENTSW at = {.dwStructSize = sizeof at, .lpszHostName = host, .dwHostNameLength = ARRAYSIZE(host), .lpszUrlPath = path, .dwUrlPathLength = ARRAYSIZE(path)};
    if (!WinHttpCrackUrl(url, 0, 0, &at) || !is_allowed(&at, host)) return false;
    HINTERNET session = WinHttpOpen(L"Oxy", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    HINTERNET server = session ? WinHttpConnect(session, host, at.nPort, 0) : NULL;
    DWORD how = WINHTTP_FLAG_REFRESH | (at.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    HINTERNET request = server ? WinHttpOpenRequest(server, L"GET", path, NULL, NULL, NULL, how) : NULL;
    bool good = request && WinHttpSendRequest(request, NULL, 0, NULL, 0, 0, 0) && WinHttpReceiveResponse(request, NULL) && read_all(request, take, own);
    if (request) WinHttpCloseHandle(request);
    if (server) WinHttpCloseHandle(server);
    if (session) WinHttpCloseHandle(session);
    return good;
}
