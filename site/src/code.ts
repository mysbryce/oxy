/** Words that get a color of their own in each language. */
const SCRIPT = "import from export default function const let return async await if else true false undefined type interface new";
const KEYWORDS: Record<string, Set<string>> = {
  blood: new Set("pub fn struct enum match move mut provide needs fails let const true false if else for in while return namespace test assert try catch is".split(" ")),
  js: new Set(SCRIPT.split(" ")),
  ts: new Set(SCRIPT.split(" ")),
  tsx: new Set(SCRIPT.split(" ")),
  json: new Set(["true", "false", "null"]),
};

/** Types whose names start with a small letter. */
const SMALL_TYPES = new Set("str bool u8 u16 u32 u64 i32 i64 f32 f64 string number boolean".split(" "));

/** Some code and its class: comment `c`, text `s`, keyword `k`, type `t`, function `f`, number `n`, name of a field or an attribute `m`,
 * tag `g` and sign `p`. Code without a color is only the text. */
export type Part = string | [kind: string, text: string];

/** Where we are in the code. `inside` is true in an HTML tag, and between the braces of a style rule. */
type Place = { code: string; language: string; at: number; inside: boolean };

export function colored(code: string, language: string): Part[] {
  if (language === "text") return [code];
  const place: Place = { code, language, at: 0, inside: false };
  const parts: Part[] = [];
  while (place.at < code.length) {
    const start = place.at;
    const kind = step(place);
    const text = code.slice(start, place.at);
    if (kind === "s" && language === "blood") parts.push(...filledText(text));
    else if (kind) parts.push([kind, text]);
    else if (typeof parts.at(-1) === "string") parts[parts.length - 1] += text;
    else parts.push(text);
  }
  return parts;
}

/** A Blood text can have code in it: `"Count: ${s.count}"`. */
function filledText(text: string): Part[] {
  const from = text.indexOf("${");
  const to = from < 0 ? -1 : text.indexOf("}", from);
  if (to < 0) return text ? [["s", text]] : [];
  return [["s", text.slice(0, from)], ["p", "${"], ...colored(text.slice(from + 2, to), "blood"), ["p", "}"], ...filledText(text.slice(to + 1))];
}

/** Goes to the end of the next part, and says what it is. */
function step(p: Place): string {
  const c = p.code[p.at];
  const before = p.code[p.at - 1] ?? " ";
  const first = before <= " ";
  const line = p.at === 0 || before === "\n";
  const take = (pattern: RegExp) => {
    pattern.lastIndex = p.at;
    const found = pattern.exec(p.code);
    if (found) p.at += found[0].length;
    return found?.[0] ?? "";
  };
  const next = () => /\S/.exec(p.code.slice(p.at).replaceAll("\n", "\0"))?.[0];
  const slashes = p.language === "blood" || p.language in { js: 0, ts: 0, tsx: 0 };
  if ((slashes && take(/\/\/.*/y)) || (p.language === "sh" && first && take(/#.*/y))) return "c";
  if (take(p.language === "blood" || p.language === "html" ? /"(\\.|[^"\\\n])*"?/y : /"(\\.|[^"\\\n])*"?|'(\\.|[^'\\\n])*'?/y)) return p.language === "json" && next() === ":" ? "m" : "s";
  if (p.language === "sh") {
    if (!/[\w@-]/.test(c) || (c === "-" && !first)) { p.at++; return ""; }
    take(/\S+/y);
    return line ? "f" : first && c === "-" ? "m" : "";
  }
  if (/\d/.test(c) || (p.language === "css" && p.inside && c === "#")) {
    take(p.language === "css" ? /.(\w|%|\.(?=\w)|-(?=\w))*/y : /.(\w|%|\.(?=\w))*/y);
    return p.language === "html" ? "" : "n";
  }
  const word = take(p.language === "css" || p.language === "html" ? /[\w@](\w|-(?=\w))*/y : /[\w@]\w*/y);
  if (word) return kindOf(p, word, before, next());
  p.at++;
  if (c === "{" || c === "<") p.inside = true;
  if (c === "}" || c === ">") p.inside = false;
  return c > " " && c < "\x7f" ? "p" : "";
}

function kindOf(p: Place, word: string, before: string, next?: string): string {
  if (p.language === "html") return before === "<" || before === "/" ? "g" : p.inside ? "m" : "";
  if (word[0] === "@" || KEYWORDS[p.language]?.has(word)) return "k";
  if (p.language === "css") {
    if (next === "(") return "f";
    if (p.inside) return next === ":" ? "m" : "";
    return { ":": "k", ".": "t", "#": "t", "[": "m", "=": "s" }[before] ?? "g";
  }
  if (SMALL_TYPES.has(word) || /^[A-Z]/.test(word)) return "t";
  if (p.code[p.at] === "(") return "f";
  return next === ":" && p.language !== "tsx" ? "m" : "";
}
