# Tasks, made with Vite, React and TypeScript

```text
react/
  src-oxy/         the desktop side, in Blood
    main.blood     the window, the state, and what each message does to it
    oxy.json       the app's title, and where its page is
  src-webview/     the page, as any Vite project
    src/App.tsx
    src/oxy.d.ts   the types of the state and the messages. `oxy` writes this file
```

```sh
cd src-webview
npm install
cd ..
oxy dev
```

`oxy` runs in this folder. It starts Vite in `src-webview/` and Blood in `src-oxy/`. The finished app is in `src-oxy/release/` after `oxy build`.

`oxy build` runs `tsc` first, so a message that `main.blood` does not have stops the build.

To start an app of your own this way, run `oxy new my-app --webview`. Replace its `src-webview/` with the folder that your web tool makes, such as with `npm create vite`, and add `dev`, `devUrl`, `build` and `types` to `src-oxy/oxy.json` as in this example.
