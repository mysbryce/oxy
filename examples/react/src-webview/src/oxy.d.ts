// `oxy` writes this file from the app's Blood code. Do not change it.

export interface State {
  tasks: Task[];
  next: number;
}

export type Msg =
  | { Add: string }
  | { Toggle: number }
  | { Remove: number }
  | "RemoveDone";

export interface Task {
  id: number;
  text: string;
  done: boolean;
}


export interface Oxy {
  /** Runs `listener` with the state now and after every change. Returns a function that stops it. */
  onState(listener: (state: State) => void): () => void;
  /** Sends a message to the app's `update`. The promise resolves after the new state has arrived. */
  send(msg: Msg): Promise<void>;
  /** The `id` of this window. */
  readonly window: string;
}

declare global {
  const oxy: Oxy;
}
