/** The folders in `content/`. The first one is the original, and its pages are at the top of the website. To add a language, add its
 * folder with a `words.json`, and its name here. A page that it does not have yet shows the English text. */
export const LANGUAGES = ["en", "th", "ja", "zh", "es"] as const;
export type Code = (typeof LANGUAGES)[number];

/** The menu: a group, which is a name in `words.json`, and its pages. */
export const MENU = [
  { name: "group_start", pages: ["install", "first-app", "structure", "messages", "showcase"] },
  { name: "group_native", pages: ["native", "style", "components"] },
  { name: "group_webview", pages: ["webview", "web-tools", "safety"] },
  { name: "group_both", pages: ["desktop", "windows", "testing", "plugins"] },
  { name: "group_give", pages: ["installers", "updates", "reference"] },
  // One page for each component of a native app. They are last, so that everything above them stays in sight.
  { name: "group_buttons", pages: inside("button button-group toggle toggle-group") },
  { name: "group_forms", pages: inside("form field input input-group number-input input-otp checkbox switch radio-group select combobox slider calendar date-picker") },
  { name: "group_pages", pages: inside("tabs sidebar breadcrumb pagination navigation-menu accordion carousel resizable") },
  { name: "group_content", pages: inside("card item log table data-table badge avatar chart image alert empty progress spinner skeleton separator kbd link symbol") },
  { name: "group_front", pages: inside("dialog alert-dialog drawer menu context-menu menubar popover hover-card tooltip toast command") },
];
function inside(names: string): string[] { return names.split(" ").map((name) => `components/${name}`); }

/** Where the website is. Only search engines and link previews need the full address. */
export const ADDRESS = "https://oxy.bloodpkgs.org";
export const SOURCE = "https://github.com/mysbryce/oxy";

/** The address of a page. `index` is the first page of a language. */
export function pathOf(code: string, name: string): string {
  const folder = code === LANGUAGES[0] ? "/" : `/${code}/`;
  return name === "index" ? folder : folder + name;
}

/** The language and the page at an address. */
export function placeOf(path: string): { code: Code; name: string } {
  const parts = path.split("/").filter(Boolean);
  const code = LANGUAGES.slice(1).find((other) => other === parts[0]);
  if (code) parts.shift();
  return { code: code ?? LANGUAGES[0], name: parts.join("/") || "index" };
}
