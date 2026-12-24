// `first-app/index.html` becomes `first-app.html`, because GitHub Pages then shows it at `/first-app`, without going to `/first-app/` first.
// A page that does not exist gets the page of React Router for unknown addresses.
import { readdirSync, renameSync, rmdirSync } from "node:fs";
import { LANGUAGES } from "./src/languages.ts";

const out = "out/client";
for (const code of LANGUAGES) {
  const folder = code === LANGUAGES[0] ? out : `${out}/${code}`;
  for (const entry of readdirSync(folder, { withFileTypes: true })) {
    if (!entry.isDirectory() || entry.name === "assets" || (LANGUAGES as readonly string[]).includes(entry.name)) continue;
    renameSync(`${folder}/${entry.name}/index.html`, `${folder}/${entry.name}.html`);
    rmdirSync(`${folder}/${entry.name}`);
  }
}
renameSync(`${out}/__spa-fallback.html`, `${out}/404.html`);
