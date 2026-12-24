import { useSyncExternalStore } from "react";

/** What draws the window on each system. */
export const SYSTEMS = {
  windows: { name: "Windows", native: "Direct3D 12", webview: "WebView2" },
  linux: { name: "Linux", native: "Vulkan", webview: "WebKitGTK" },
  macos: { name: "macOS", native: "Metal", webview: "WKWebView" },
};
export type System = keyof typeof SYSTEMS;

const watching = new Set<() => void>();
function watch(changed: () => void) {
  watching.add(changed);
  return () => watching.delete(changed);
}

// A script in the head has found it before this runs. On a slow computer, the reader can also have chosen another one already.
const early = typeof document === "undefined" ? null : document.querySelector<HTMLInputElement>("#os :checked");
let system = typeof document === "undefined" ? undefined : ((early?.value ?? document.documentElement.dataset.os) as System);
if (early) save(early.value);

/** The reader's system, which is also `data-os` on the page, for the style. Nobody knows it while the website is made. */
export function useSystem(): System | undefined {
  return useSyncExternalStore(watch, () => system, () => undefined);
}

export function setSystem(chosen: System) {
  system = chosen;
  save(chosen);
  for (const changed of watching) changed();
}

function save(chosen: string) {
  try { localStorage.setItem("os", chosen); } catch {}
}
