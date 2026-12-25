import { type RouteConfig, route } from "@react-router/dev/routes";
import { LANGUAGES, pathOf } from "./languages.ts";

// One route shows every page, `/first-app` and `/th/components/button`, so what is around the text stays in place when the reader goes to another page or language.
export default [route("llms.txt", "llms.ts", { id: "llms" }), route("llms-full.txt", "llms.ts", { id: "llms-full" }), ...LANGUAGES.map((code) => route(`${pathOf(code, "search")}.json`, "search-index.ts", { id: `search-${code}` })), route(":first?/:second?/:third?", "page.tsx", { id: "page" })] satisfies RouteConfig;
