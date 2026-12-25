# Use Vite, React and TypeScript

Oxy works with any web tool, because it only loads the result. The tool has a folder of its own, so its commands, its editor settings and its packages work as always.

```text
my-app/
  src-oxy/          the desktop side, in Blood
    main.blood
    state/
    oxy.json
  src-webview/      the page, a normal Vite project
    package.json
    src/App.tsx
    src/oxy.d.ts    written by oxy
```

## Set it up

You need [Node.js](https://nodejs.org). Run `oxy create`, choose Webview, and then a framework. Oxy gets that template from [Vite](https://vite.dev/), puts a small app in it that uses your state and messages, and installs the packages. `oxy create my-app --vite react-ts` does the same without questions. These are the names of the templates:

| Framework | TypeScript | JavaScript |
|---|---|---|
| React | `react-ts` | `react` |
| React + React Compiler | `react-compiler-ts` | `react-compiler` |
| Vue | `vue-ts` | `vue` |
| Svelte | `svelte-ts` | `svelte` |
| Solid | `solid-ts` | `solid` |
| Preact | `preact-ts` | `preact` |
| Lit | `lit-ts` | `lit` |
| Qwik | `qwik-ts` | `qwik` |
| No framework | `vanilla-ts` | `vanilla` |

The tool's commands are in `src-oxy/oxy.json`:

```json src-oxy/oxy.json
{
  "title": "My app",
  "page": "../src-webview/dist",
  "dev": "npm run dev",
  "devUrl": "http://localhost:5173",
  "build": "npm run build",
  "types": "../src-webview/src/oxy.d.ts"
}
```

Paths start at `src-oxy/`, and the commands run in `src-webview/`. Now `oxy dev` starts Vite and shows its page, which changes as you save. `oxy build` runs `build` and packs the folder that `page` names.

For another tool, put its files in `src-webview/` and change these commands.

## Add Oxy to a page that you have

In the folder of a web project, `oxy init` adds one folder, `src-oxy/`, and changes nothing else:

```sh
cd my-page
oxy init
oxy dev
```

It reads `package.json` to find the web tool, its commands and the package manager, and writes them into `src-oxy/oxy.json`. It knows Vite, SvelteKit, Next.js, Nuxt, Astro, Angular, Create React App and Vue CLI. Look at what it prints, because your project can use another port or another folder.

The page then has the object `oxy`, as [Show a web page](webview.md) explains. In a normal browser it is missing, so ask for it first if your page must also work there: `if (window.oxy)`.

An app has no web server. A tool that also makes a server, such as Next.js or SvelteKit, has to write its pages as files.

## Types from Blood

`types` names a file, and `oxy` writes the TypeScript types of your state and messages into it. This Blood code

```blood
@derive(std.Json) pub struct Task { id: u64, text: str, done: bool = false }
@derive(std.Json) pub struct State { tasks: Vec<Task> = [] }
@derive(std.Json) pub enum Msg { Add(str), Toggle(u64), RemoveDone }
```

becomes these types:

```ts src-webview/src/oxy.d.ts
export interface State { tasks: Task[]; }
export type Msg = { Add: string } | { Toggle: number } | "RemoveDone";
export interface Task { id: number; text: string; done: boolean; }
```

The editor then knows every field and message. When `build` runs `tsc` first, a wrong message stops the build:

```text
src/App.tsx(31,71): error TS2345: Argument of type '"RemoveAll"' is not assignable to parameter of type 'Msg'.
```

## Use the state in React

```tsx src/App.tsx
import { useEffect, useState } from "react";
import type { State } from "./oxy";

export function useOxyState(): State | undefined {
  const [state, setState] = useState<State>();
  useEffect(() => oxy.onState(setState), []);
  return state;
}
```

A new app has this in `src/App.tsx`, and the other frameworks have the same in their own way. A component calls `useOxyState()` and sends messages with `oxy.send({ Toggle: task.id })`. [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react) is the whole app, with tests.
