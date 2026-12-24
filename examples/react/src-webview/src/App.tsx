import { type FormEvent, useState } from "react";
import type { Task } from "./oxy";
import { useOxyState } from "./useOxyState";

export function App() {
  const state = useOxyState();
  const [text, setText] = useState("");
  if (!state) return null;

  const add = (event: FormEvent) => {
    event.preventDefault();
    oxy.send({ Add: text });
    setText("");
  };
  const left = state.tasks.filter((task) => !task.done).length;

  return (
    <main>
      <h1>Tasks</h1>
      <form onSubmit={add}>
        <input aria-label="New task" placeholder="What is next?" value={text} onChange={(event) => setText(event.target.value)} />
        <button>Add</button>
      </form>
      <ul>
        {state.tasks.map((task) => (
          <Row key={task.id} task={task} />
        ))}
      </ul>
      <footer>
        <span>{left === 1 ? "1 task left" : `${left} tasks left`}</span>
        {left < state.tasks.length && <button onClick={() => oxy.send("RemoveDone")}>Remove finished</button>}
      </footer>
    </main>
  );
}

function Row({ task }: { task: Task }) {
  return (
    <li className={task.done ? "done" : undefined}>
      <label>
        <input type="checkbox" checked={task.done} onChange={() => oxy.send({ Toggle: task.id })} />
        {task.text}
      </label>
      <button aria-label={`Remove ${task.text}`} onClick={() => oxy.send({ Remove: task.id })}>
        ×
      </button>
    </li>
  );
}
