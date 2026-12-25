import { existsSync, readFileSync } from "node:fs";
import { type Code, LANGUAGES, MENU, pathOf } from "./languages.ts";
import { type Article, type Inline, inline, read } from "./markdown.ts";

/** In Thai, a line must not start with the sign that repeats a word, so the space before it does not break. */
function textOf(path: string): string {
  return readFileSync(path, "utf8").replaceAll("\r\n", "\n").replaceAll(" ๆ", "\u{a0}ๆ");
}

export const ORDER = MENU.flatMap((group) => group.pages);

/** The text of a page. `missing` says that it is the English one, because this language does not have it yet. */
export function articleOf(code: Code, name: string): Article & { missing: boolean } {
  const folder = (code: Code) => pathOf(code, name).replace(/[^/]*$/, "");
  const english = read(textOf(`content/en/${name}.md`), undefined, folder("en"));
  const own = `content/${code}/${name}.md`;
  const missing = code !== "en" && !existsSync(own);
  const article = code === "en" || missing ? english : read(textOf(own), english, folder(code));
  for (const block of article.blocks) {
    for (const picture of block.kind === "picture" ? [block] : block.kind === "example" ? [block.picture] : block.kind === "cards" ? block.items.map((item) => item.picture) : []) Object.assign(picture, sizeOf(picture.path));
  }
  return { ...article, missing };
}

/** A PNG says its size in its first bytes. Ours have two pixels for each point. */
function sizeOf(path: string): { width: number; height: number } {
  const start = readFileSync(`public/assets/${path}`).subarray(16, 24);
  return { width: start.readUInt32BE(0) / 2, height: start.readUInt32BE(4) / 2 };
}

export type Words = Record<string, Inline[]>;

/** What is around the text of every page. */
export function language(code: Code) {
  const words = JSON.parse(textOf(`content/${code}/words.json`)) as Record<string, string>;
  return {
    code,
    words: Object.fromEntries(Object.entries(words).map(([name, text]) => [name, inline(text)])) as Words,
    titles: Object.fromEntries(ORDER.map((name) => [name, articleOf(code, name).title])),
    languages: LANGUAGES.map((other) => ({ code: other, name: (JSON.parse(textOf(`content/${other}/words.json`)) as Record<string, string>).name })),
  };
}
export type Language = ReturnType<typeof language>;

export { textOf };
