import { lazy, type ReactNode, Suspense, useEffect } from "react";
import { isRouteErrorResponse, Links, Meta, Outlet, Scripts, ScrollRestoration, useLocation, useRouteError } from "react-router";
import icon from "../../brand/icon.png";
import anuphan from "./fonts/Anuphan.woff2";
import doto from "./fonts/Doto.woff2";
import geist from "./fonts/Geist.woff2";
import geistMono from "./fonts/GeistMono.woff2";
import icons from "./icons.svg?raw";
import { LANGUAGES, placeOf } from "./languages.ts";
import "./style.css";
import { useSystem } from "./system.ts";

/** Runs before the browser draws the page: the reader's system, or the windows would change their look a moment later. The page for
 * unknown addresses is one file for all languages, so it gets its language here. And addresses once ended in `.html`. */
const FIRST = `{ let os; try { os = localStorage.getItem("os") } catch {}
if (!["windows", "linux", "macos"].includes(os)) os = /Mac/.test(navigator.userAgent) ? "macos" : /Linux|X11/.test(navigator.userAgent) ? "linux" : "windows";
document.documentElement.dataset.os = os;
const code = location.pathname.split("/")[1];
if (${JSON.stringify(LANGUAGES)}.includes(code)) document.documentElement.lang = code;
const path = location.pathname.replace(/(index)?\\.html$/, "");
if (path !== location.pathname) history.replaceState(null, "", path + location.search + location.hash) }`;

export function Layout({ children }: { children: ReactNode }) {
  const { code } = placeOf(useLocation().pathname);
  const system = useSystem();
  const thai = code === "th";
  return (
    <html lang={code} data-os={system} suppressHydrationWarning>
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

let shown = ""; // the address of the last page that worked

export default function App() {
  const { pathname } = useLocation();
  useEffect(() => { shown = pathname; }, [pathname]);
  return <Outlet />;
}

export function HydrateFallback() {
  return null;
}

const Lost = lazy(() => import("./lost.tsx"));

/** A link that did not work can also mean that the website has a new version, or that the network was away for a moment. So the browser
 * loads the page once more by itself, as it does with a normal link, and only says that something is wrong when that does not help. A
 * page that fails after it was shown is not loaded again, or that would never end. */
export function ErrorBoundary() {
  const error = useRouteError();
  const { pathname } = useLocation();
  const again = shown !== "" && shown !== pathname;
  useEffect(() => { if (again) location.reload(); }, [again]);
  return again ? null : <Suspense><Lost missing={isRouteErrorResponse(error) && error.status === 404} /></Suspense>;
}
