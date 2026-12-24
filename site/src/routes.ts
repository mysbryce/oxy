import { type RouteConfig, route } from "@react-router/dev/routes";

// One route shows every page, `/first-app` and `/th/first-app`, so what is around the text stays in place when the reader goes to another page or language.
export default [route("llms.txt", "llms.ts", { id: "llms" }), route("llms-full.txt", "llms.ts", { id: "llms-full" }), route(":first?/:second?", "page.tsx", { id: "page" })] satisfies RouteConfig;
