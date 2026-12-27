# Security

Oxy is young, and so is Blood. Before 1.0, read this page and test an app well before you give it to people.

## Report a problem

Do not open a public issue. Open the repository's **Security** tab, choose **Report a vulnerability**, and include:

- what the problem is and what someone could do with it
- the steps to make it happen
- your operating system, and whether the app uses the native or webview front end

Please keep the problem private until a fix is available.

## Problems in Blood

If the problem is in Blood itself, follow [Blood's security policy](https://github.com/anomalyco/blood/blob/dev/.github/SECURITY.md).

## Supported versions

Until version 1.0, only the latest release gets security fixes.

## What a scanner finds in Oxy

A scanner such as [blood-scanner](https://github.com/hashgraph-online/blood-scanner) names these parts of Oxy. They are there on purpose:

| Rule | Where | Why |
|---|---|---|
| `FFI_SELF` | `win/` and `linux/` in `pkg/oxy` | Blood reaches windows, the webview and the desktop only through C. The developer's computer compiles this code, and the repository has no compiled file. |
| `FFI_DEP` | every example | Blood asks each app to allow this C code by name. The examples allow only Oxy's own packages and Blood's `ui`. |
| `LIBC_BYPASS` | `pkg/oxy/cli` | Blood's terminal package needs it for the questions of `oxy create`. `oxy dev` uses it to see whether the web tool's server has started. |
| `PROCESS_EXEC` | `pkg/oxy/cli` | The `oxy` command runs Blood, Git, the package manager and the web tool. Their commands come from the developer and from `oxy.json`, never from a page. |
| `UNAUDITED_CRYPTO_USE` | `msi.blood`, `update.blood`, `release.blood` | SHA-256 makes the identifiers in an `.msi`. Ed25519 signs an update, and the app checks that signature. Nobody has audited Blood's `std.crypto`, so an app also loads its updates only over `https`, or in a test from the same computer. |
| `ENCODED_BLOB` | `pkg/oxy/cli/icon.blood` | The icon of a new app, a PNG file as text. `blood run brand.main` writes it again. |

`pkg/oxy/cli` is the `oxy` command, and no app contains it.
