# WebView2 SDK files

Unchanged files from Microsoft's [`Microsoft.Web.WebView2`](https://www.nuget.org/packages/Microsoft.Web.WebView2) NuGet package, kept here so that people who build apps with Oxy install nothing extra. The package also has a compiled loader, which Oxy does not use: `../runtime.c` finds the runtime and starts it. Microsoft's terms are in `LICENSE.txt` and `NOTICE.txt`.

- Version: 1.0.4402.50
- SHA-256 of the `.nupkg` file: `ce932a5fc2e49a050839434eec3d31f8ff0b7cb8e2ffcc79cb541b256f4b1f2b`

To update, download the new `.nupkg` (it is a zip file), copy these files over the old ones, and change the two lines above:

| In the package | Here |
|---|---|
| `build/native/include/WebView2.h` | `WebView2.h` |
| `LICENSE.txt`, `NOTICE.txt` | the same names |
