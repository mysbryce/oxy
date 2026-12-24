// Notifications, with the Windows Runtime. Its C names are long, so the ones used here get short names first.
#include "desktop.h"
#include <roapi.h>
#include <stdio.h>
#include <winstring.h>
#include <windows.data.xml.dom.h>
#include <windows.ui.notifications.h>

typedef __x_ABI_CWindows_CData_CXml_CDom_CIXmlDocument XmlDocument;
typedef __x_ABI_CWindows_CData_CXml_CDom_CIXmlDocumentIO XmlReader;
typedef __x_ABI_CWindows_CUI_CNotifications_CIToastNotification Toast;
typedef __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationFactory ToastFactory;
typedef __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationManagerStatics ToastManager;
typedef __x_ABI_CWindows_CUI_CNotifications_CIToastNotifier Notifier;

// The Windows SDK has these numbers only in its C++ headers' comments and types.
static const IID XML_DOCUMENT = {0xf7f3a506, 0x1e87, 0x42d6, {0xbc, 0xfb, 0xb8, 0xc8, 0x09, 0xfa, 0x54, 0x94}};
static const IID XML_READER = {0x6cd0e74e, 0xee65, 0x4489, {0x9e, 0xbf, 0xca, 0x43, 0xe8, 0x7b, 0xa6, 0x37}};
static const IID TOAST_FACTORY = {0x04124b20, 0x82c6, 0x4229, {0xb1, 0x09, 0xfd, 0x9e, 0xd4, 0x66, 0x2b, 0x53}};
static const IID TOAST_MANAGER = {0x50ac103f, 0xd235, 0x4598, {0xbb, 0xef, 0x98, 0xfe, 0x4d, 0x1a, 0x3a, 0xd4}};

static HSTRING string(const wchar_t *text) {
    HSTRING out = NULL;
    WindowsCreateString(text, (UINT32)wcslen(text), &out);
    return out;
}

// Adds `text` to the XML in `to`, which has room for six times its length.
static void add_escaped(wchar_t *to, const wchar_t *text) {
    for (to += wcslen(to); *text; text++) {
        const wchar_t *as = *text == L'&' ? L"&amp;" : *text == L'<' ? L"&lt;" : *text == L'>' ? L"&gt;" : NULL;
        if (as) while (*as) *to++ = *as++;
        else if (*text >= L' ' || *text == L'\n' || *text == L'\t') *to++ = *text; // XML allows no other control characters
    }
    *to = 0;
}

// Windows shows a notification only for an app that it knows by name. An installer will do this with a shortcut later.
static HRESULT register_app(const wchar_t *id, const wchar_t *app) {
    static const wchar_t place[] = L"Software\\Classes\\AppUserModelId\\";
    wchar_t *key = calloc(sizeof place / sizeof *place + wcslen(id), sizeof *key);
    if (!key) return E_OUTOFMEMORY;
    wcscpy_s(key, sizeof place / sizeof *place, place);
    wcscat_s(key, sizeof place / sizeof *place + wcslen(id), id);
    LSTATUS status = RegSetKeyValueW(HKEY_CURRENT_USER, key, L"DisplayName", REG_SZ, app, (DWORD)((wcslen(app) + 1) * sizeof *app));
    free(key);
    return HRESULT_FROM_WIN32(status);
}

static HRESULT read_xml(const wchar_t *xml, XmlDocument **out) {
    HSTRING class = string(RuntimeClass_Windows_Data_Xml_Dom_XmlDocument), text = string(xml);
    IInspectable *object = NULL;
    XmlReader *reader = NULL;
    HRESULT hr = RoActivateInstance(class, &object);
    if (SUCCEEDED(hr)) hr = IInspectable_QueryInterface(object, &XML_READER, (void **)&reader);
    if (SUCCEEDED(hr)) hr = __x_ABI_CWindows_CData_CXml_CDom_CIXmlDocumentIO_LoadXml(reader, text);
    if (SUCCEEDED(hr)) hr = IInspectable_QueryInterface(object, &XML_DOCUMENT, (void **)out);
    if (reader) __x_ABI_CWindows_CData_CXml_CDom_CIXmlDocumentIO_Release(reader);
    if (object) IInspectable_Release(object);
    WindowsDeleteString(class), WindowsDeleteString(text);
    return hr;
}

static HRESULT show(const wchar_t *id, const wchar_t *xml) {
    HSTRING toast_class = string(RuntimeClass_Windows_UI_Notifications_ToastNotification), manager_class = string(RuntimeClass_Windows_UI_Notifications_ToastNotificationManager), app = string(id);
    XmlDocument *document = NULL;
    ToastFactory *factory = NULL;
    ToastManager *manager = NULL;
    Toast *toast = NULL;
    Notifier *notifier = NULL;
    HRESULT hr = read_xml(xml, &document);
    if (SUCCEEDED(hr)) hr = RoGetActivationFactory(toast_class, &TOAST_FACTORY, (void **)&factory);
    if (SUCCEEDED(hr)) hr = __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationFactory_CreateToastNotification(factory, document, &toast);
    if (SUCCEEDED(hr)) hr = RoGetActivationFactory(manager_class, &TOAST_MANAGER, (void **)&manager);
    if (SUCCEEDED(hr)) hr = __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationManagerStatics_CreateToastNotifierWithId(manager, app, &notifier);
    if (SUCCEEDED(hr)) hr = __x_ABI_CWindows_CUI_CNotifications_CIToastNotifier_Show(notifier, toast);
    if (notifier) __x_ABI_CWindows_CUI_CNotifications_CIToastNotifier_Release(notifier);
    if (toast) __x_ABI_CWindows_CUI_CNotifications_CIToastNotification_Release(toast);
    if (manager) __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationManagerStatics_Release(manager);
    if (factory) __x_ABI_CWindows_CUI_CNotifications_CIToastNotificationFactory_Release(factory);
    if (document) __x_ABI_CWindows_CData_CXml_CDom_CIXmlDocument_Release(document);
    WindowsDeleteString(toast_class), WindowsDeleteString(manager_class), WindowsDeleteString(app);
    return hr;
}

// Returns 0, or a Windows error.
int32_t oxy_desktop_show(const uint8_t *id, size_t id_len, const uint8_t *app, size_t app_len, const uint8_t *title, size_t title_len, const uint8_t *body, size_t body_len) {
    HRESULT com = RoInitialize(RO_INIT_SINGLETHREADED);
    wchar_t *texts[] = {oxy_desktop_to_wide(id, id_len), oxy_desktop_to_wide(app, app_len), oxy_desktop_to_wide(title, title_len), oxy_desktop_to_wide(body, body_len)};
    wchar_t *xml = calloc((title_len + body_len) * 6 + 200, sizeof *xml);
    HRESULT hr = texts[0] && texts[1] && texts[2] && texts[3] && xml ? register_app(texts[0], texts[1]) : E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) {
        wcscpy_s(xml, 200, L"<toast><visual><binding template=\"ToastGeneric\"><text>");
        add_escaped(xml, texts[2]);
        wcscpy_s(xml + wcslen(xml), 20, L"</text><text>");
        add_escaped(xml, texts[3]);
        wcscpy_s(xml + wcslen(xml), 50, L"</text></binding></visual></toast>");
        hr = show(texts[0], xml);
    }
    for (int i = 0; i < 4; i++) free(texts[i]);
    free(xml);
    if (SUCCEEDED(com)) RoUninitialize();
    return FAILED(hr) ? hr : 0;
}
