/** The text under one heading of a page. The text before the first heading has the page's own title as `heading`. */
export type Entry = { to: string; page: string; heading: string; text: string };
export type Found = Entry & { near: string };

/** The words that a reader looks for, as one pattern with a group for `split`. */
export function patternOf(query: string): RegExp | undefined {
  const words = query.trim().split(/\s+/).filter(Boolean).map((word) => word.replace(/[\\^$.*+?()[\]{}|]/g, "\\$&"));
  return words.length ? new RegExp(`(${words.join("|")})`, "gi") : undefined;
}

/** The places that have every word, the best first: a heading counts more than a page's title, and a title more than any number of
 * matches in the text. Parts of words count too, because Thai, Japanese and Chinese have no spaces between words. */
export function find(entries: Entry[], query: string): Found[] {
  const words = query.toLowerCase().trim().split(/\s+/).filter(Boolean);
  if (!words.length) return [];
  const found = [];
  for (const entry of entries) {
    const heading = entry.heading.toLowerCase(), page = entry.page.toLowerCase(), text = entry.text.toLowerCase();
    const points = words.map<number>((word) => (heading.startsWith(word) ? 5 : heading.includes(word) ? 4 : page.includes(word) ? 2 : Math.min(text.split(word).length - 1, 9) / 9));
    if (points.every(Boolean)) found.push({ entry, points: points.reduce((sum, each) => sum + each, 0) });
  }
  return found.sort((a, b) => b.points - a.points).slice(0, 20).map(({ entry }) => ({ ...entry, near: near(entry.text, query) }));
}

/** The text around the first word that was found. */
function near(text: string, query: string): string {
  const at = Math.max(0, text.search(patternOf(query)!));
  const start = at < 40 ? 0 : text.indexOf(" ", at - 40) + 1 || at;
  return (start ? "… " : "") + text.slice(Math.min(start, at), at + 160);
}
