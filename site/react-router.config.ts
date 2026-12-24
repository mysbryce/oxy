import type { Config } from "@react-router/dev/config";
import { LANGUAGES, MENU, pathOf } from "./src/languages.ts";

// Every page in every language becomes a file. No server runs our code.
const pages = ["index", ...MENU.flatMap((group) => group.pages)];

export default {
  appDirectory: "src",
  buildDirectory: "out",
  ssr: false,
  prerender: { paths: ["/llms.txt", "/llms-full.txt", ...LANGUAGES.map((code) => `${pathOf(code, "search")}.json`), ...LANGUAGES.flatMap((code) => pages.map((name) => pathOf(code, name)))], concurrency: 8 },
} satisfies Config;
