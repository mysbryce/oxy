# Use Vite, React and TypeScript

Oxy works with any web tool, because it only loads the result. The tool has a folder of its own, so its commands, its editor settings and its packages work as always.

```text
my-app/
  src-oxy/          the desktop side, in Blood
    main.blood
    oxy.json
  src-webview/      the page, a normal Vite project
    package.json
    src/App.tsx
    src/oxy.d.ts    written by oxy
```

## Set it up

1. Make an app: `oxy new my-app --webview`.
2. Delete `src-webview/`, and make a Vite project with that name: `npm create vite@latest src-webview`. Then run `npm install` in it.
3. Name the tool's commands in `src-oxy/oxy.json`:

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

```tsx useOxyState.ts
import { useEffect, useState } from "react";
import type { State } from "./oxy";

export function useOxyState(): State | undefined {
  const [state, setState] = useState<State>();
  useEffect(() => oxy.onState(setState), []);
  return state;
}
```

A component calls `useOxyState()` and sends messages with `oxy.send({ Toggle: task.id })`. [examples/react](https://github.com/mysbryce/oxy/tree/main/examples/react) is the whole app, with tests.
