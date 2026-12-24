import { Link, useLinkClickHandler } from "react-router";
import type { ReactNode } from "react";
import type { Words } from "./content.server.ts";
import type { Inline } from "./markdown.ts";

/** Text with code, bold words and links in it. */
export function Text({ parts }: { parts: Inline[] }) {
  return parts.map((part, i) =>
    typeof part === "string" ? part
      : "code" in part ? <code key={i}>{part.code}</code>
        : "strong" in part ? <strong key={i}>{part.strong}</strong>
          : <To key={i} to={part.to}><Text parts={part.text} /></To>);
}

/** A word of the website in the reader's language. */
export function Say({ words, name }: { words: Words; name: string }) {
  return <Text parts={words[name] ?? [`[${name}]`]} />;
}

type LinkProps = { to: string; children: ReactNode; className?: string; rel?: string; "aria-current"?: "page" };

/** A link. Pages of the docs open without loading the website again, and the browser gets their text when the mouse comes near. */
export function To({ to, children, ...more }: LinkProps) {
  if (to.startsWith("#")) return <ToHeading to={to} {...more}>{children}</ToHeading>;
  return to.startsWith("/") && !to.endsWith(".txt") ? <Link to={to} prefetch="intent" {...more}>{children}</Link> : <a href={to} {...more}>{children}</a>;
}

/** React Router has to know about these clicks, or it goes to the place where the reader was before. Its own `Link` would write the
 * address of the page too, with a slash at the end that the website does not have. */
function ToHeading({ to, children, ...more }: LinkProps) {
  const click = useLinkClickHandler<HTMLAnchorElement>(to);
  return <a href={to} onClick={click} {...more}>{children}</a>;
}
