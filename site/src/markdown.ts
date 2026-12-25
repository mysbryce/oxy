import { type Part, colored } from "./code.ts";
import { ADDRESS } from "./languages.ts";

/** A piece of a line: plain text, code, bold words, or a link. */
export type Inline = string | { code: string } | { strong: string } | { to: string; text: Inline[] };
export type Heading = { kind: "heading"; level: 2 | 3; id: string; text: Inline[] };
export type Code = { kind: "code"; icon: string; name: string; parts: Part[] };
/** `width` and `height` are in points, so that the text below stays in place while the picture loads. `content.server.ts` adds them. */
export type Picture = { kind: "picture"; path: string; alt: string; width?: number; height?: number };
export type Block =
  | Heading
  | { kind: "text"; text: Inline[] }
  | Code
  | { kind: "list"; ordered: boolean; items: Inline[][] }
  | { kind: "table"; head: Inline[][]; rows: Inline[][][] }
  | { kind: "alert"; alert: "note" | "warning"; text: Inline[] }
  | Picture
  /** A picture right above the code that draws it. */
  | { kind: "example"; picture: Picture; code: Code }
  /** A list of nothing but links to component pages. Each one shows the first picture of its page. */
  | { kind: "cards"; items: { to: string; text: string; picture: Picture }[] }
  | { kind: "only"; system: string; blocks: Block[] };

export type Article = {
  title: string;
  /** The first paragraph, as plain text. */
  lead: string;
  blocks: Block[];
  headings: Heading[];
  /** The code blocks as Markdown, from fence to fence. Translations use those of the English page. */
  codes: string[];
  /** The addresses that the page links to, as they are in the Markdown. */
  links: string[];
};

/** Reads the part of Markdown that our pages use: headings, paragraphs, lists, tables, notes as on GitHub (`> [!NOTE]`), code, pictures, and
 * `::: windows` to `:::` for what only one system needs. A translation has `[code]` where the English page has a code
 * block, so that code exists only once. It also gets the English headings' ids, so that a link works in every language.
 * `folder` is the address of the folder that the page is in. */
export function read(markdown: string, english?: Article, folder = "/"): Article {
  const a: Article = { title: "", lead: "", blocks: [], headings: [], codes: [], links: [] };
  const lines = markdown.split("\n").map((line) => line.trimEnd());
  let blocks = a.blocks;
  let i = 0;
  const words = (text: string) => inline(text, folder, a.links);
  const while_ = (fits: RegExp) => {
    const found = [];
    while (i < lines.length && fits.test(lines[i])) found.push(lines[i++]);
    return found;
  };
  while (i < lines.length) {
    const line = lines[i++];
    const heading = /^(##|###) (.*)/.exec(line);
    if (!line) continue;
    if (line.startsWith("# ")) a.title = line.slice(2);
    else if (heading) {
      const text = words(heading[2]);
      const block: Heading = { kind: "heading", level: heading[1].length as 2 | 3, id: english?.headings[a.headings.length]?.id ?? idOf(plain(text)), text };
      blocks.push(block);
      a.headings.push(block);
    } else if (line === "[code]" || line.startsWith("```")) {
      const own = line === "[code]" ? undefined : [line, ...while_(/^(?!```$)/)].join("\n");
      if (own !== undefined) i++;
      const block = own ?? english?.codes[a.codes.length] ?? "```";
      a.codes.push(block);
      const above = blocks.at(-1);
      if (above?.kind === "picture") blocks[blocks.length - 1] = { kind: "example", picture: above, code: codeBlock(block) };
      else blocks.push(codeBlock(block));
    } else if (line === ":::") blocks = a.blocks;
    else if (line.startsWith("::: ")) {
      const only = { kind: "only" as const, system: line.slice(4), blocks: [] };
      blocks.push(only);
      blocks = only.blocks;
    } else if (/^(- |\d\. )/.test(line)) {
      const ordered = !line.startsWith("- ");
      i--;
      const items = while_(ordered ? /^\d\. / : /^- /).map((item) => item.slice(ordered ? 3 : 2));
      const cards = items.map((item) => /^\[(.*)\]\(components\/([\w-]+)\.md\)$/.exec(item));
      const read = items.map(words);
      if (cards.every((card) => card !== null)) blocks.push({ kind: "cards", items: cards.map(([, text, name]) => ({ to: `${folder}components/${name}`, text, picture: { kind: "picture", path: `pictures/${name}.png`, alt: "" } })) });
      else blocks.push({ kind: "list", ordered, items: read });
    } else if (line.startsWith("|")) {
      i--;
      const [head, , ...rows] = while_(/^\|/).map((row) => cells(row).map(words));
      blocks.push({ kind: "table", head, rows });
    } else if (line === "> [!NOTE]" || line === "> [!WARNING]") {
      blocks.push({ kind: "alert", alert: line === "> [!NOTE]" ? "note" : "warning", text: words(lines[i++].slice(2)) });
    } else if (line.startsWith("![")) {
      const [, alt, path] = /^!\[(.*?)\]\((.*)\)$/.exec(line)!;
      blocks.push({ kind: "picture", path, alt });
    } else {
      const text = words(line);
      a.lead ||= plain(text);
      blocks.push({ kind: "text", text });
    }
  }
  return a;
}

/** The names above code blocks that do not give one after their language: ```` ```blood main_tests.blood ````. */
const FILES: Record<string, string> = { sh: "Terminal", powershell: "PowerShell", blood: "main.blood", css: "app.style", html: "index.html", js: "JavaScript" };

function codeBlock(block: string): Code {
  const [first, ...code] = block.split("\n");
  const [, given, name] = /^```(\S*) ?(.*)/.exec(first)!;
  const language = given === "powershell" ? "sh" : given;
  return { kind: "code", icon: language === "sh" || language === "blood" ? language : "code", name: language === "text" ? "" : name || FILES[given] || given, parts: colored(code.join("\n").trimEnd(), language) };
}

/** A `|` inside a cell is written as `\|`. */
function cells(row: string): string[] {
  return row.slice(1, -1).split(/(?<!\\)\|/).map((cell) => cell.trim().replaceAll("\\|", "|"));
}

/** Code, bold words and links. */
export function inline(text: string, folder = "/", links: string[] = []): Inline[] {
  const found: Inline[] = [];
  let end = 0;
  for (const m of text.matchAll(/`([^`]*)`|\*\*(.*?)\*\*|\[((?:`[^`]*`|[^\]`])*)\]\(([^)]*)\)/g)) {
    if (m.index > end) found.push(text.slice(end, m.index));
    end = m.index + m[0].length;
    if (m[1] !== undefined) found.push({ code: m[1] });
    else if (m[2] !== undefined) found.push({ strong: m[2] });
    else {
      links.push(m[4]);
      const page = /^([\w./-]+)\.md(#.*)?$/.exec(m[4]);
      const to = page ? new URL(page[1], `${ADDRESS}${folder}`).pathname + (page[2] ?? "") : /^(\w+:\/\/|#)/.test(m[4]) ? m[4] : `/${m[4].replace(/^(\.\.\/)+/, "")}`;
      found.push({ to, text: inline(m[3]) });
    }
  }
  if (end < text.length) found.push(text.slice(end));
  return found;
}

/** The words without their marks. */
export function plain(text: Inline[]): string {
  return text.map((part) => (typeof part === "string" ? part : "code" in part ? part.code : "strong" in part ? part.strong : plain(part.text))).join("");
}

function idOf(text: string): string {
  return text.toLowerCase().replace(/[^a-z0-9]+/g, "-").replace(/^-|-$/g, "");
}
