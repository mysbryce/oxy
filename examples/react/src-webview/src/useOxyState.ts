import { useEffect, useState } from "react";
import type { State } from "./oxy";

/** The app's state, which lives in `state.blood`. It is undefined until the first answer. */
export function useOxyState(): State | undefined {
  const [state, setState] = useState<State>();
  useEffect(() => oxy.onState(setState), []);
  return state;
}
