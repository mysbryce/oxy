// Where the page may go: the app's own site, and the websites that the app lists. What it may load is in the policy that
// `window.c` gives to WebKit. Run `tests/linux.py` after any change: it attacks this file.
#include "webview.h"

// `https://example.com`, without the port that everyone expects. NULL when it cannot be read.
static char *site_of(const char *address) {
    GUri *uri = address ? g_uri_parse(address, G_URI_FLAGS_SCHEME_NORMALIZE, NULL) : NULL;
    const char *host = uri ? g_uri_get_host(uri) : NULL;
    char *site = NULL;
    if (host && *host) {
        const char *scheme = g_uri_get_scheme(uri);
        const int port = g_uri_get_port(uri), usual = strcmp(scheme, "https") == 0 ? 443 : 80;
        char *low = g_ascii_strdown(host, -1);
        site = port == -1 || port == usual ? g_strdup_printf("%s://%s", scheme, low) : g_strdup_printf("%s://%s:%d", scheme, low, port);
        g_free(low);
    }
    if (uri) g_uri_unref(uri);
    return site;
}

// Whether the address belongs to one of the app's `websites`.
bool oxy_webview_is_listed(const char *address) {
    g_autofree char *site = site_of(address), *listed = g_strdup_printf(" %s ", site ? site : "");
    return site && strstr(app.sites, listed);
}

// Only a window's own page may go to the app's files. The website in a `View` may not.
static bool may_go(const char *address, bool is_page) {
    // These have no site of their own, and get the rules of the page that made them.
    if (g_str_has_prefix(address, "about:") || g_str_has_prefix(address, "blob:") || g_str_has_prefix(address, "data:")) return true;
    g_autofree char *site = site_of(address), *own = site_of(app.address);
    return (is_page && site && g_strcmp0(site, own) == 0) || oxy_webview_is_listed(address);
}

static gboolean decide(WebKitWebView *view, WebKitPolicyDecision *decision, WebKitPolicyDecisionType type, gpointer is_page) {
    (void)view;
    if (type == WEBKIT_POLICY_DECISION_TYPE_RESPONSE) return FALSE;
    WebKitNavigationAction *action = webkit_navigation_policy_decision_get_navigation_action(WEBKIT_NAVIGATION_POLICY_DECISION(decision));
    if (may_go(webkit_uri_request_get_uri(webkit_navigation_action_get_request(action)), is_page != NULL)) return FALSE;
    webkit_policy_decision_ignore(decision);
    return TRUE;
}

void oxy_webview_start_rules(WebKitWebView *view, bool is_page) {
    g_signal_connect(view, "decide-policy", G_CALLBACK(decide), GINT_TO_POINTER(is_page));
}
