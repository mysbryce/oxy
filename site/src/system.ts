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

// A script in the head has found it before this runs.
let system = typeof document === "undefined" ? undefined : (document.documentElement.dataset.os as System);

/** The reader's system, which is also `data-os` on the page, for the style. Nobody knows it while the website is made. */
export function useSystem(): System | undefined {
  return useSyncExternalStore(watch, () => system, () => undefined);
}

export function setSystem(chosen: System) {
  system = chosen;
  try { localStorage.setItem("os", system); } catch {}
  for (const changed of watching) changed();
}
