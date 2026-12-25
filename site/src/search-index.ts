import { articleOf, ORDER } from "./content.server.ts";
import type { Entry } from "./find.ts";
import { pathOf, placeOf } from "./languages.ts";
import { type Block, plain } from "./markdown.ts";
import type { Route } from "./+types/search-index";

/** What the search looks through, one file for each language: `/search.json` and `/th/search.json`. The browser loads it when somebody opens the search. */
export function loader({ request }: Route.LoaderArgs) {
  const { code } = placeOf(new URL(request.url).pathname);
  return Response.json(ORDER.flatMap((name) => {
    const { title, blocks } = articleOf(code, name);
    const parts: Entry[] = [{ to: pathOf(code, name), page: title, heading: title, text: "" }];
    const add = (block: Block) => {
      if (block.kind === "only") block.blocks.forEach(add);
      else if (block.kind === "heading") parts.push({ to: `${pathOf(code, name)}#${block.id}`, page: title, heading: plain(block.text), text: "" });
      else parts.at(-1)!.text += ` ${textOf(block)}`;
    };
    blocks.forEach(add);
    return parts.map((part) => ({ ...part, text: part.text.replace(/\s+/g, " ").trim() }));
  }));
}

function textOf(block: Exclude<Block, { kind: "only" | "heading" }>): string {
  if (block.kind === "example") return `${block.picture.alt} ${textOf(block.code)}`;
  if (block.kind === "cards") return block.items.map((item) => item.text).join(" ");
  if (block.kind === "code") return block.parts.map((part) => (typeof part === "string" ? part : part[1])).join("");
  if (block.kind === "list") return block.items.map(plain).join(" ");
  if (block.kind === "table") return [block.head, ...block.rows].flat().map(plain).join(" ");
  return block.kind === "picture" ? block.alt : plain(block.text);
}
