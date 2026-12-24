import type { ReactNode } from "react";
import { isRouteErrorResponse, Links, Meta, Outlet, Scripts, ScrollRestoration, useRouteError, useRouteLoaderData } from "react-router";
import icon from "../../brand/icon.png";
import anuphan from "./fonts/Anuphan.woff2";
import doto from "./fonts/Doto.woff2";
import geist from "./fonts/Geist.woff2";
import geistMono from "./fonts/GeistMono.woff2";
import icons from "./icons.svg?raw";
import type { loader } from "./page.tsx";
import "./style.css";
import { useSystem } from "./system.ts";
import { Window } from "./window.tsx";

/** Runs before the browser draws the page: the reader's system, or the windows would change their look a moment later. And addresses
 * once ended in `.html`. */
const FIRST = `{ let os; try { os = localStorage.getItem("os") } catch {}
if (!["windows", "linux", "macos"].includes(os)) os = /Mac/.test(navigator.userAgent) ? "macos" : /Linux|X11/.test(navigator.userAgent) ? "linux" : "windows";
document.documentElement.dataset.os = os;
const path = location.pathname.replace(/(index)?\\.html$/, "");
if (path !== location.pathname) history.replaceState(null, "", path + location.search + location.hash) }`;

export function Layout({ children }: { children: ReactNode }) {
  const language = useRouteLoaderData<typeof loader>("page")?.language;
  const system = useSystem();
  const thai = language?.code === "th";
  return (
    <html lang={language?.code ?? "en"} data-os={system} suppressHydrationWarning>
      <head>
        <meta charSet="utf-8" />
        <meta name="viewport" content="width=device-width, initial-scale=1" />
        <Meta />
        <link rel="icon" href={icon} />
        {[geist, geistMono, doto].map((font) => <link key={font} rel="preload" as="font" type="font/woff2" href={font} crossOrigin="anonymous" />)}
        {/* On the other pages it comes later, for readers who go to the Thai ones. */}
        <link key={String(thai)} rel={thai ? "preload" : "prefetch"} as="font" type="font/woff2" href={anuphan} crossOrigin="anonymous" />
        <Links />
        <script dangerouslySetInnerHTML={{ __html: FIRST }} />
      </head>
      <body>
        {/* In every page, so that the icons are there at once. */}
        <div hidden dangerouslySetInnerHTML={{ __html: icons }} />
        {children}
        <ScrollRestoration />
        <Scripts />
      </body>
    </html>
  );
}

export default function App() {
  return <Outlet />;
}

export function HydrateFallback() {
  return null;
}

export function ErrorBoundary() {
  const error = useRouteError();
  const why = isRouteErrorResponse(error) && error.status === 404 ? "There is no such page." : "This page did not load.";
  return (
    <main className="wrap">
      <title>Oxy</title>
      <Window title="Oxy">
        <div className="pad">
          <h1>{why}</h1>
          <p><a href="/">Go to the first page</a></p>
        </div>
      </Window>
    </main>
  );
}
