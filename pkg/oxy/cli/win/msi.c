// Writes the database of a Windows installer. `msi.blood` says what goes into it, one step after the other.
#include "cli.h"
#include <wtypes.h>
#include <msi.h>
#include <msiquery.h>

enum { STEP = 0x1e, FIELD = 0x1f }; // the signs between two steps, and between the parts of one

static wchar_t *part(wchar_t **rest) {
    wchar_t *start = *rest, *end = start ? wcschr(start, FIELD) : NULL;
    if (end) *end = 0;
    *rest = end ? end + 1 : NULL;
    return start ? start : L"";
}

// Does one step. `row` has what the next statement puts in place of its `?`.
static UINT take(MSIHANDLE database, MSIHANDLE about, MSIHANDLE row, wchar_t *step) {
    wchar_t *rest = step, kind = *part(&rest), *first = part(&rest), *second = part(&rest);
    UINT at = (UINT)wcstoul(first, NULL, 10), code = 0;
    switch (kind) {
    case L't': return MsiRecordSetStringW(row, at, second);
    case L'n': return MsiRecordSetInteger(row, at, (int)wcstol(second, NULL, 10));
    case L'f': return MsiRecordSetStreamW(row, at, second);
    // The facts that Windows reads before the database: https://learn.microsoft.com/windows/win32/msi/summary-property-descriptions
    case L'T': return MsiSummaryInfoSetPropertyW(about, at, VT_LPSTR, 0, NULL, second);
    case L'N': return MsiSummaryInfoSetPropertyW(about, at, at == 1 ? VT_I2 : VT_I4, (int)wcstol(second, NULL, 10), NULL, NULL);
    // Reads a table from a text file. It is the only way to say that the database has UTF-8 text.
    case L'i': return MsiDatabaseImportW(database, first, second);
    case L's': {
        MSIHANDLE view = 0;
        code = MsiDatabaseOpenViewW(database, first, &view);
        if (!code) code = MsiViewExecute(view, row);
        if (view) MsiViewClose(view), MsiCloseHandle(view);
        MsiRecordClearData(row);
        return code;
    }
    }
    return ERROR_INVALID_DATA;
}

// Returns 0, or the error code of Windows. Then `failed` is the number of the step, counted from 1.
int32_t oxy_cli_make_msi(const uint8_t *path, size_t path_len, const uint8_t *steps, size_t steps_len, int32_t *failed) {
    wchar_t *file = oxy_cli_to_wide(path, path_len), *text = oxy_cli_to_wide(steps, steps_len);
    MSIHANDLE database = 0, about = 0, row = MsiCreateRecord(16);
    UINT code = !file || !text || !row ? ERROR_NOT_ENOUGH_MEMORY : MsiOpenDatabaseW(file, MSIDBOPEN_CREATEDIRECT, &database);
    if (!code) code = MsiGetSummaryInformationW(database, NULL, 20, &about);
    *failed = 0;
    for (wchar_t *step = text; !code && step && *step;) {
        wchar_t *end = wcschr(step, STEP);
        if (end) *end = 0;
        ++*failed;
        code = take(database, about, row, step);
        step = end ? end + 1 : NULL;
    }
    if (!code) code = MsiSummaryInfoPersist(about);
    if (about) MsiCloseHandle(about);
    if (!code) code = MsiDatabaseCommit(database);
    if (row) MsiCloseHandle(row);
    if (database) MsiCloseHandle(database);
    free(file), free(text);
    return (int32_t)code;
}
