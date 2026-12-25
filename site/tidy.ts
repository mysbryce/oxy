// `first-app/index.html` becomes `first-app.html`, because GitHub Pages then shows it at `/first-app`, without going to `/first-app/` first.
// A page that does not exist gets the page of React Router for unknown addresses.
import { readdirSync, renameSync, rmdirSync } from "node:fs";
import { LANGUAGES } from "./src/languages.ts";

const out = "out/client";
function tidy(folder: string, languages: readonly string[] = []) {
  for (const entry of readdirSync(folder, { withFileTypes: true })) {
    if (!entry.isDirectory() || entry.name === "assets") continue;
    const inside = `${folder}/${entry.name}`;
    tidy(inside);
    if (languages.includes(entry.name)) continue; // the first page of a language stays in its folder
    renameSync(`${inside}/index.html`, `${inside}.html`);
    if (readdirSync(inside).length === 0) rmdirSync(inside);
  }
}
tidy(out, LANGUAGES);
renameSync(`${out}/__spa-fallback.html`, `${out}/404.html`);
