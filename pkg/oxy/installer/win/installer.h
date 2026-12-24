// Shared by the C files of the package `oxy.installer`.
#pragma once
#include <windows.h>
#include <msi.h>
#include <msiquery.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// unpack.c. The installer that Windows runs, next to this program. False when there is none, so this is only a preview.
bool oxy_installer_find_msi(wchar_t *path, DWORD room);

// app.c. A text about the app: a property such as `ProductName`, or the name of its folder or its program.
bool oxy_installer_ask(const wchar_t *query, wchar_t *out, DWORD room);
