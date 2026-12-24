# AGENTS.md

This file provides guidance to coding agents working in this repository.

## Project

Oxy: "A lightweight, cross-platform desktop application framework built with Blood." It fills the same role as Tauri or Electron, with [Blood](https://blood-lang.org/) as the implementation language.

An Oxy app picks one of two front ends:

1. **Webview:** HTML/CSS/JS in the operating system's webview, as Tauri does: WebView2 on Windows, WKWebView on macOS, WebKitGTK on Linux. Do not bundle a browser engine.
2. **Native:** Oxy's own component library, built on Blood's `pkg/ui` and drawn entirely by it, with no webview or HTML involved.

The framework's color theme is blue and dark grey. The docs website uses the same theme. It should share the mood of https://blood-lang.org/ (near-black, technical, dithered art) without copying its layout or look. The approved design is `design/palette.html`. Git ignores that folder, so the file may be missing in a fresh clone.

| Token | Hex | Use |
|---|---|---|
| `bg` | `#090A0C` | page |
| `surface` | `#0F1114` | window body |
| `raised` | `#16191E` | title bars, inputs, notes |
| `divider` | `#23272E` | decorative lines |
| `control-border` | `#666E7C` | control outlines |
| `text` | `#E6E8EC` | main text |
| `text-muted` | `#8F96A3` | secondary text |
| `primary` | `#12329A` | button fill, selection |
| `primary-hover` | `#1740C4` | button hover |
| `primary-pressed` | `#0E2775` | button pressed |
| `accent` | `#4A7FF2` | links, focus ring, code keywords; the darkest blue to use for text |
| `accent-soft` | `#A9C1F5` | inline code, strings |

`PLAN.md` lists the work in order; do the current task before later ones, move its **Now** line when a task is done, and keep it a plain numbered list. Use the terms in `GLOSSARY.md`. Commit messages follow `CONTRIBUTING.md`.

**Status (2026-12-24):** no source code exists yet. Update this file when the workspace layout, entry points and decisions below become real.

## Commands

`check`, `lint`, `test`, `run` and `build` were run with Blood v0.0.21 on Windows in a new test project. The other flags come from Blood's docs and CLI source. Run them inside a `package.blood` or `workspace.blood` tree; elsewhere `check`, `test` and `build` exit 2.

```sh
blood check                          # typecheck and ownership
blood lint                           # --fix applies fixes, --fix --dry-run previews them
blood test                           # all tests
blood test path/to/foo_tests.blood   # one file
blood test -k "part of test name"    # one test, by name filter; no match exits 2
blood test --failed                  # rerun failures
blood run <pkg>.main                 # run an entry point
blood build <pkg>.main -o app.exe    # add --release for an optimized build
```

`blood fmt` is not implemented.

## Blood reference

Blood is pre-alpha and breaks compatibility between releases. Do not write it from memory or by analogy with Rust. Look things up offline with the installed compiler:

- `blood guide <topic>`: `language`, `ownership`, `effects`, `ffi`, `ui`, `packages`, `testing`, `concurrency`, `style`, `traps`
- `blood map --sig 'ui.*'` lists signatures; `blood show SYM` prints a definition

Source: https://github.com/anomalyco/blood (branch `dev`).

Easy to get wrong:

- There are no imports. Only prelude items are bare; write full paths such as `std.json.Value`.
- Manifests are `package.blood` and `workspace.blood`, in Blood syntax, not TOML. The `toolchain: "X.Y.Z"` field pins the compiler.
- Functions declare effects with `needs { ... }` and errors with `fails { ... }`. Services are supplied with `provide { ... }`.
- Tests go in a sibling `foo_tests.blood`.
- Packages get no capabilities by default. Grant them through `caps` on the `Dep`.

## Platform constraints that shape the design

- **Windows support in Blood is experimental.** The target is `x86_64-pc-windows-msvc`. It needs Clang 16+, `lld-link`, the Visual Studio C++ Build Tools and a Windows SDK. Blood's own docs say `pkg/ui` desktop apps on Windows passed only on an earlier compiler.
- **Put WebView2's COM code in C.** Calling a COM vtable from Blood requires `std.Unsafe`, which only `std`, the compiler and local packages declaring `ffi` may hold. Oxy is an external dependency in its users' apps, so it cannot rely on it. Instead, compile C files through `ffi: Ffi { windows: Link { c_sources: [...], libs: [...] } }`, expose flat C functions, and bind them with `extern service`. Blood's `pkg/ui/win/*.c` and `pkg/ui/package.blood` are the working example.
- **Callbacks from C into Blood** use `@c_fn("symbol")`.
- **Apps that depend on Oxy** must set `allow_ffi: true` on the `Dep` and list Oxy's callbacks in `allow_callbacks`. Keep that callback list short and stable, because it is part of the public API.
- **Blood has no webview package.** It does have `pkg/ui`, a GPU-drawn native toolkit (Direct3D 12 on Windows, Metal on macOS, wgpu/Vulkan on Linux).
- **`pkg/ui` can place a native subview but does not create one.** `View.surface(key, slot_id, w, h)` reserves a layout slot, and `Scene.surface(slot_id)` returns its rect, clip and visibility. Creating the webview and moving it to that rect is Oxy's job. On Windows that needs the parent HWND, and the only accessor found (`ui_win_hwnd_for_host`) is documented as being for internal shell tests. Solve that first if a webview must sit inside a `pkg/ui` window; a webview-only window can use Oxy's own Win32 code.

## Not decided yet

Ask before settling this in code:

- How to obtain the WebView2 SDK header and loader (Microsoft's `Microsoft.Web.WebView2` NuGet package).
