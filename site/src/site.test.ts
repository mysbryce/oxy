import assert from "node:assert/strict";
import { existsSync, readdirSync, readFileSync } from "node:fs";
import { test } from "node:test";
import { APP, app, examples } from "../pictures/make.ts";
import { colored } from "./code.ts";
import { articleOf, language, ORDER } from "./content.server.ts";
import { find } from "./find.ts";
import { LANGUAGES, pathOf, placeOf } from "./languages.ts";
import { read } from "./markdown.ts";

test("a page of Markdown becomes blocks", () => {
  const a = read("# Title\n\nSay `a < b` and [more `x`](install.md#get).\n\n## One, two\n\n- first\n\n| A | B |\n|---|---|\n| `x\\|y` | [out](https://example.com/a.md) |\n\n::: windows\n\nHere.\n\n:::\n\n```sh\nls\n```\n");
  assert.equal(a.title, "Title");
  assert.equal(a.lead, "Say a < b and more x.");
  assert.deepEqual(a.codes, ["```sh\nls"]);
  assert.deepEqual(a.links, ["install.md#get", "https://example.com/a.md"]);
  assert.deepEqual(a.blocks, [
    { kind: "text", text: ["Say ", { code: "a < b" }, " and ", { to: "/install#get", text: ["more ", { code: "x" }] }, "."] },
    { kind: "heading", level: 2, id: "one-two", text: ["One, two"] },
    { kind: "list", ordered: false, items: [["first"]] },
    { kind: "table", head: [["A"], ["B"]], rows: [[[{ code: "x|y" }], [{ to: "https://example.com/a.md", text: ["out"] }]]] },
    { kind: "only", system: "windows", blocks: [{ kind: "text", text: ["Here."] }] },
    { kind: "code", icon: "sh", name: "Terminal", parts: [["f", "ls"]] },
  ]);
});

test("a translation takes its code and the ids of its headings from the English page", () => {
  const english = read("# A\n\n## Run it\n\n```sh\nls\n```\n");
  const a = read("# ก\n\n## เปิดแอป\n\n[code]\n\n[ต่อ](install.md)", english, "/th/");
  assert.equal(a.headings[0].id, "run-it");
  assert.deepEqual(a.codes, english.codes);
  assert.deepEqual(a.blocks.at(-1), { kind: "text", text: [{ to: "/th/install", text: ["ต่อ"] }] });
});

test("every language has all the words, and its pages match the English ones", () => {
  const wrong = [];
  const names = Object.keys(language("en").words);
  for (const code of LANGUAGES) {
    const { words } = language(code);
    for (const name of names) if (!words[name]) wrong.push(`${code}/words.json has no ${name}`);
    for (const name of ORDER) {
      const a = articleOf(code, name), english = articleOf("en", name);
      for (const part of ["codes", "headings", "links"] as const) if (a[part].length !== english[part].length) wrong.push(`${code}/${name}.md has another number of ${part}`);
      for (const link of a.links) if (!english.links.includes(link) && link !== "../llms-full.txt") wrong.push(`${code}/${name}.md has a link that the English page does not have: ${link}`);
    }
  }
  assert.deepEqual(wrong, []);
});

test("every link inside the docs leads to a page and to a heading that is there", () => {
  const wrong = [];
  for (const name of ORDER) {
    for (const link of articleOf("en", name).links) {
      if (link.includes("://") || link === "llms-full.txt") continue;
      const [file, id] = link.split("#");
      const page = file ? new URL(file, `http://x/${name}`).pathname.slice(1).replace(".md", "") : name;
      if (!existsSync(`content/en/${page}.md`)) wrong.push(`${name}.md: ${link}`);
      else if (id && !articleOf("en", page).headings.some((heading) => heading.id === id)) wrong.push(`${name}.md: ${link}`);
    }
  }
  assert.deepEqual(wrong, []);
});

test("a picture and the code below it belong together, and a list of components becomes cards", () => {
  const a = read("# A\n\n![B](pictures/b.png)\n\n```blood\nx\n```\n\n![C](pictures/c.png)\n\n[Up](../desktop.md#files) and [near](menu.md)\n\n```sh\nls\n```\n", undefined, "/th/components/");
  assert.deepEqual(a.blocks.map((block) => block.kind), ["example", "picture", "text", "code"]);
  assert.deepEqual(a.codes, ["```blood\nx", "```sh\nls"]);
  assert.deepEqual(a.blocks[2], { kind: "text", text: [{ to: "/th/desktop#files", text: ["Up"] }, " and ", { to: "/th/components/menu", text: ["near"] }] });
  const [cards] = read("- [Button](components/button.md)\n- [Data table](components/data-table.md)\n", undefined, "/th/").blocks;
  assert.ok(cards.kind === "cards");
  assert.deepEqual(cards.items.map((item) => [item.to, item.text, item.picture.path]), [["/th/components/button", "Button", "pictures/button.png"], ["/th/components/data-table", "Data table", "pictures/data-table.png"]]);
  assert.equal(read("- [Button](components/button.md)\n- and more\n").blocks[0].kind, "list");
});

test("every component has a page in the menu, on the page with all of them, and in the app that draws the pictures", () => {
  const files = readdirSync("content/en/components").map((file) => `components/${file.replace(".md", "")}`);
  const menu = ORDER.filter((name) => name.startsWith("components/"));
  assert.deepEqual([...menu].sort(), files.sort());
  assert.deepEqual(articleOf("en", "components").links.filter((link) => link.startsWith("components/")), menu.map((name) => `${name}.md`));
  for (const code of LANGUAGES) for (const name of menu) assert.equal(articleOf(code, name).title, articleOf("en", name).title);
  assert.equal(readFileSync(APP, "utf8").replaceAll("\r\n", "\n"), app(examples()), "run `node pictures/make.ts --draw` and commit what changes");
});

test("every picture is there, and every page of a component starts with one", () => {
  const used = new Set(["home.png", "symbol-all.png"]);
  for (const name of ORDER) {
    const { blocks } = articleOf("en", name);
    const pictures = blocks.flatMap((block) => (block.kind === "example" ? [block.picture] : block.kind === "picture" ? [block] : []));
    for (const { path, width } of pictures) { used.add(path.replace("pictures/", "")); assert.ok(width! <= 720, path); }
    if (name.startsWith("components/")) assert.equal(`components/${pictures[0]?.path.slice(9, -4)}`, name);
    for (const code of LANGUAGES) {
      const own = articleOf(code, name).blocks.flatMap((block) => (block.kind === "example" ? [block.picture] : block.kind === "picture" ? [block] : []));
      assert.deepEqual(own.map((each) => each.path), pictures.map((each) => each.path), `${code}/${name}.md`);
    }
  }
  assert.deepEqual(readdirSync("public/assets/pictures").sort(), [...used].sort());
});

test("an address and a page belong together", () => {
  for (const code of LANGUAGES) for (const name of ["index", ...ORDER]) assert.deepEqual(placeOf(pathOf(code, name)), { code, name });
  assert.equal(pathOf("th", "first-app"), "/th/first-app");
  assert.equal(pathOf("en", "components/button"), "/components/button");
  assert.deepEqual(placeOf("/th"), { code: "th", name: "index" });
});

test("code gets a color for each kind of word", () => {
  const shown = (code: string, name: string) => colored(code, name).map((part) => (typeof part === "string" ? part : `${part[0]}:${part[1]}`)).join("|");
  assert.equal(shown("fn a(s: State) { b(6.0) } // x", "blood"), "k:fn| |f:a|p:(|m:s|p::| |t:State|p:)| |p:{| |f:b|p:(|n:6.0|p:)| |p:}| |c:// x");
  assert.equal(shown('"n: ${s}!"', "blood"), 's:"n: |p:${|s|p:}|s:!"');
  assert.equal(shown(".a:hover { gap: 8px }", "css"), "p:.|t:a|p::|k:hover| |p:{| |m:gap|p::| |n:8px| |p:}");
  assert.equal(shown("<b data-x>y</b>", "html"), "p:<|g:b| |m:data-x|p:>|y|p:<|p:/|g:b|p:>");
  assert.equal(shown("oxy new a --webview # x", "sh"), "f:oxy| new a |m:--webview| |c:# x");
});

test("the search finds every word, and a heading before the text", () => {
  const entries = [
    { to: "/a", page: "Menus", heading: "Menus", text: "Say `set_tray(WINDOW, lines)` for an icon in the tray." },
    { to: "/a#tray", page: "Menus", heading: "The tray", text: "An app can stay there (or not)." },
    { to: "/b", page: "ติดตั้ง", heading: "ติดตั้ง", text: "เปิดหน้าต่างใหม่ได้เลย" },
  ];
  const places = (query: string) => find(entries, query).map((each) => each.to);
  assert.deepEqual(places("tray"), ["/a#tray", "/a"]);
  assert.deepEqual(places(" TRAY  lines "), ["/a"]);
  assert.deepEqual(places("(or"), ["/a#tray"]);
  assert.deepEqual(find([{ ...entries[0], text: "one icon" }, { ...entries[1], text: "icon, icon" }], "icon").map((each) => each.to), ["/a#tray", "/a"]);
  assert.deepEqual(places("หน้าต่าง"), ["/b"]);
  assert.deepEqual([places(""), places("  "), places("tray nowhere")], [[], [], []]);
  const [far] = find([{ to: "/", page: "", heading: "", text: `${"word ".repeat(40)}needle and more` }], "needle");
  assert.match(far.near, /^… (word ){7}needle and more$/);
});
