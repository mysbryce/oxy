// Turns the examples of the component pages into a Blood app, and draws each one that has a picture. So every example compiles, and a
// picture shows exactly the code below it. `node pictures/make.ts` writes only the app, `--draw` also builds it and draws, and names
// after that draw only those pictures. It needs Windows, whose fonts and symbols the pictures show, and opens no window.
import { execFile, execFileSync } from "node:child_process";
import { copyFileSync, mkdirSync, readdirSync, readFileSync, writeFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { promisify } from "node:util";
import { cropped } from "./crop.ts";

const run = promisify(execFile);
const site = fileURLToPath(new URL("..", import.meta.url));
const pages = `${site}content/en/components`;

/** How the pictures look that are not a column of 360 points. `row`: next to each other. `open`: the first control is open.
 * `center`: in the middle, where the mouse is. `window`: a whole window. */
const LAYOUTS: Record<string, [layout: string, width?: number]> = {
  "avatar": ["row"], "avatar-group": ["row"], "badge": ["row"], "breadcrumb": ["row"], "breadcrumb-menu": ["row"], "button": ["row"], "button-group": ["row"], "button-group-value": ["row"],
  "button-group-vertical": ["row"], "button-off": ["row"], "button-size": ["row"], "button-symbol": ["row"], "calendar": ["row"], "calendar-words": ["row"], "checkbox-alone": ["row"], "image": ["row"],
  "image-ratio": ["row"], "input-otp": ["row"], "kbd": ["row"], "kbd-button": ["row"], "kbd-code": ["row"], "link": ["row"], "pagination": ["row"], "separator-row": ["row"], "skeleton": ["row"], "spinner": ["row"],
  "symbol": ["row"], "tabs": ["column", 420], "toggle": ["row"], "toggle-group": ["row"], "toggle-group-symbol": ["row"],
  "accordion": ["column", 460], "accordion-details": ["column", 460], "alert": ["column", 460], "card-row": ["column", 520], "command": ["column", 420], "context-menu": ["open", 420],
  "data-table": ["column", 480], "data-table-choose": ["column", 480], "empty": ["column", 420], "item": ["column", 460], "item-list": ["column", 460], "pagination-table": ["column", 480],
  "resizable": ["column", 480], "resizable-vertical": ["column", 480], "sidebar": ["column", 460], "sidebar-group": ["column", 200], "table": ["column", 520], "table-width": ["column", 420], "symbol-all": ["column", 690],
  "chart": ["center", 560], "chart-stacked": ["column", 560], "chart-line": ["column", 560], "chart-area": ["column", 560], "chart-donut": ["column", 420], "home": ["column", 860], "home-light": ["column", 724],
  "hover-card": ["center", 40], "tooltip": ["center", 34],
  "combobox": ["open", 280], "date-picker": ["open", 240], "menu": ["open"], "menu-value": ["open"], "menubar": ["open"], "navigation-menu": ["open"], "popover": ["open"], "select": ["open", 240], "select-group": ["open", 240],
  "dialog": ["window"], "alert-dialog": ["window"], "drawer": ["window"], "drawer-bottom": ["window"], "toast": ["window"], "command-dialog": ["window"],
};

export type Example = { page: string; picture: string; code: string };

/** Every example in Blood, and the picture right above it. */
export function examples(): Example[] {
  return readdirSync(pages).sort().flatMap((file) => {
    const text = readFileSync(`${pages}/${file}`, "utf8").replaceAll("\r\n", "\n");
    return [...text.matchAll(/(?:^!\[.*\]\(pictures\/(.*)\.png\)\n\n)?^```blood\n([^]*?)\n```$/gm)].map((m) => ({ page: file.replace(".md", ""), picture: m[1] ?? "", code: m[2] }));
  });
}

/** The app in Blood. An example is a function that returns its elements, and a function in one stays as it is, with a name of its own. */
export function app(all: Example[]): string {
  const functions: string[] = [], names: string[] = [];
  for (const [i, { page, picture, code }] of all.entries()) {
    const own = (name: string) => `${name}_${page.replaceAll("-", "_")}`;
    const body: string[] = [], elements: string[] = [];
    for (const part of code.split(/\n(?=[^\s\])}.])/)) {
      if (part.startsWith("fn ")) functions.push(part.replace(/^fn (\w+)/, (_, name) => `fn ${name === "update" ? own(name) : name}`));
      else (/^(let|for) /.test(part) ? body : elements).push(part.trimEnd().replaceAll("\n", "\n    "));
    }
    if (elements.length === 0) continue;
    const name = picture ? `draw_${picture.replaceAll("-", "_")}` : `${own("check")}_${i}`;
    names.push(`        "${picture && picture !== "context-menu" ? picture : name}" => ${name}(s, o)`);
    if (picture === "context-menu") {
      // Nothing here can click with the right mouse button, so for the picture the same lines are in a menu that a button opens.
      names.push(`        "context-menu" => over_area(s, o)`);
      functions.push(`fn over_area(s: State, o: oxy.native.Build<Msg>) -> Vec<oxy.native.Element<Msg>> {\n${body.map((each) => `    ${each}\n`).join("")}    [area.child(o.div(.{ className: "mouse" }, [\n${elements.join("\n").replace("o.context_menu(area,", 'o.menu(o.button("", .{ className: "decoy", ariaLabel: "Open" }),')}\n    ]))]\n}`);
    }
    functions.push(`fn ${name}(s: State, o: oxy.native.Build<Msg>) -> Vec<oxy.native.Element<Msg>> {\n${body.map((each) => `    ${each}\n`).join("")}    [\n${elements.map((each) => `        ${each.replaceAll("\n", "\n    ")}\n`).join("")}    ]\n}`);
  }
  return `/// Made by \`make.ts\` from the pages in \`content/en/components\`. Change those.\nnamespace pictures\n\n${styles()}\n\nfn example(name: str, s: State, o: oxy.native.Build<Msg>) -> Vec<oxy.native.Element<Msg>> {\n    match name {\n${names.join("\n")}\n        "symbol-all" => symbols(o)\n        _ => []\n    }\n}\n\n${functions.join("\n\n")}\n\n${symbols()}\n`;
}

/** The style files on the pages. Blood reads such a constant while it checks the app, so a mistake in one of them is found too. */
function styles(): string {
  return readdirSync(pages).sort().flatMap((file) => [...readFileSync(`${pages}/${file}`, "utf8").replaceAll("\r\n", "\n").matchAll(/^```css\n([^]*?)\n```$/gm)].map((m, i) => `const STYLE_${file.replace(".md", "").replaceAll("-", "_").toUpperCase()}_${i}: oxy.style.Sheet = oxy.style.sheet(r##"\n${m[1]}\n"##)`)).join("\n");
}

/** Every symbol with its name, from the list on their page. */
function symbols(): string {
  const names = /```text\n([^]*?)\n```/.exec(readFileSync(`${pages}/symbol.md`, "utf8").replaceAll("\r\n", "\n"))![1].split(/\s+/);
  const rows = [];
  for (let i = 0; i < names.length; i += 3) rows.push(`o.div(.{}, [${names.slice(i, i + 3).map((name) => `symbol(o, "${name}")`).join(", ")}])`);
  return `fn symbol(o: oxy.native.Build<Msg>, name: str) -> oxy.native.Element<Msg> { o.div(.{}, [o.i(name), o.span(name)]) }\n\nfn symbols(o: oxy.native.Build<Msg>) -> Vec<oxy.native.Element<Msg>> {\n    [o.div(.{ className: "names" }, [\n${rows.map((row) => `        ${row}\n`).join("")}    ])]\n}`;
}

export const APP = `${site}pictures/examples.blood`;

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const all = examples();
  writeFileSync(APP, app(all));
  const [draw, ...only] = process.argv.slice(2);
  if (draw === "--draw") {
    const out = `${site}out/pictures`;
    mkdirSync(`${out}/assets`, { recursive: true });
    copyFileSync(`${site}../brand/icon.png`, `${out}/assets/icon.png`);
    execFileSync("blood", ["build", "pictures.main", "-o", `${out}/pictures.exe`], { cwd: `${site}..`, stdio: "inherit" });
    const wanted = [...all.map((each) => each.picture), "symbol-all", "home", "home-light"].filter((name) => name && (only.length === 0 || only.includes(name)));
    // Six at a time, so that the graphics card is not too busy.
    await Promise.all(Array.from({ length: 6 }, async () => {
      for (let picture = wanted.pop(); picture; picture = wanted.pop()) {
        const example = picture.replace(/-light$/, "");
        const [layout, width = 360] = LAYOUTS[picture] ?? LAYOUTS[example] ?? ["column"];
        const env = { ...process.env, OXY_PICTURES: example === picture ? "" : "light" };
        await run(`${out}/pictures.exe`, [example, layout, `${width}`, "--headless-render", `${picture}.png`, "--frames", "120"], { cwd: out, env });
        writeFileSync(`${site}public/assets/pictures/${picture}.png`, cropped(readFileSync(`${out}/${picture}.png`), layout === "window" ? 0 : 60, example === picture ? 0 : 12)); // light on a dark website
      }
    }));
  }
}
