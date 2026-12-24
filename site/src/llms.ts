import { articleOf, language, ORDER, textOf } from "./content.server.ts";
import { ADDRESS } from "./languages.ts";
import { plain } from "./markdown.ts";
import type { Route } from "./+types/llms";

/** The docs as plain text: `llms.txt` lists the pages, and `llms-full.txt` has all of them. https://llmstxt.org/ describes the idea. */
export function loader({ request }: Route.LoaderArgs) {
  const full = new URL(request.url).pathname === "/llms-full.txt";
  const pages = ORDER.map((name) => {
    if (full) return `${textOf(`content/en/${name}.md`).trim()}\n\n`;
    const { title, lead } = articleOf("en", name);
    return `- [${title}](${ADDRESS}/${name}): ${lead}\n`;
  });
  return new Response(`# Oxy\n\n> ${plain(language("en").words.home_lead)}\n\n${pages.join("")}`, { headers: { "Content-Type": "text/plain; charset=utf-8" } });
}
