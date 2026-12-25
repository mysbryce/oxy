# Folders of an app

`oxy create` gives every app the same folders. Whoever knows one app finds their way in the next one.

## A native app

```text
my-app/
  main.blood               opens the window
  state/
    state.blood            what the app knows, and what each message changes
    state_tests.blood      its tests, which need no window
  view/
    view.blood             what the window shows
    app.style              how it looks
  tests/
    window_tests.blood     uses the real window, as a person would
  oxy.json                 the title, the publisher and a description
  package.blood            the version, and the packages that the app uses
  icon.png
  AGENTS.md                a guide for AI agents
```

## A webview app

Here the page takes the place of `view/`. It has a folder of its own, because it is a normal web project:

```text
my-app/
  src-oxy/                 the desktop side, in Blood
    main.blood
    state/
    tests/
    oxy.json
    package.blood
    icon.png
  src-webview/             the page
    index.html
    style.css
  AGENTS.md
```

[With Vite](web-tools.md), `src-webview/` has the files of the framework.

## When the app grows

| You add | It goes in |
|---|---|
| a part of the window, such as its settings | `view/settings.blood`, and its look in `view/settings.style` |
| something new that the app knows | a file for each topic, such as `state/tasks.blood` |
| a server, a file, or work in another thread | `services/`, such as `services/connection.blood` |
| pictures | `assets/` |
| fonts | `fonts/` |

A test of a function stays next to that function. Only a test that needs the window goes in `tests/`.

All Blood files of an app start with the same `namespace`, so each one can use what is in the others, without an import. You can also move a file to another folder and change nothing in it. `oxy` finds the tests and the style files in every folder.

The [chat](showcase.md) has these folders too, so you can see them in a larger app.

> [!NOTE]
> Only `src-oxy/` and `src-webview/` are names that `oxy` knows. The others are a suggestion, and an app with all its Blood files in one folder works as before.
