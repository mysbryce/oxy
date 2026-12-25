# Tasks, made with Vite, React and TypeScript

```text
react/
  src-oxy/         the desktop side, in Blood
    main.blood     opens the window
    state/         the state, and what each message does to it
    tests/         the tests that use the window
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

`oxy build` runs `tsc` first, so a message that `state.blood` does not have stops the build.

To start an app of your own this way, run `oxy create my-app --vite react-ts`.
