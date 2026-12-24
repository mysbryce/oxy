import { useEffect, useRef } from "react";
import { data, useLocation } from "react-router";
import banner from "../../brand/banner.png";
import type { Route } from "./+types/page";
import { articleOf, language, ORDER } from "./content.server.ts";
import { Docs } from "./docs.tsx";
import { Home } from "./home.tsx";
import { ADDRESS, LANGUAGES, pathOf, placeOf } from "./languages.ts";
import { plain } from "./markdown.ts";
import { Taskbar } from "./taskbar.tsx";
import { Say, To } from "./words.tsx";

/** Runs only while the website is made. The browser gets what it returns as a file. */
export function loader({ params }: Route.LoaderArgs) {
  const { code, name } = placeOf(`${params.first ?? ""}/${params.second ?? ""}`);
  if (name === "index") return { language: language(code), name };
  if (!ORDER.includes(name)) throw data(null, 404);
  const { title, lead, blocks, headings, missing } = articleOf(code, name);
  const parts = headings.filter((heading) => heading.level === 2).map(({ id, text }) => ({ id, text: plain(text) }));
  return { language: language(code), name, article: { title, lead, blocks, parts, missing } };
}

export function meta({ loaderData }: Route.MetaArgs): Route.MetaDescriptors {
  if (!loaderData) return [];
  const { language, name, article } = loaderData;
  const title = article ? `${article.title} · Oxy` : `Oxy · ${plain(language.words.home_title)}`;
  const lead = article?.lead ?? plain(language.words.home_lead);
  return [
    { title },
    { name: "description", content: lead },
    { property: "og:title", content: title },
    { property: "og:description", content: lead },
    { property: "og:image", content: ADDRESS + banner },
    { tagName: "link", rel: "canonical", href: ADDRESS + pathOf(language.code, name) },
    ...LANGUAGES.map((code) => ({ tagName: "link" as const, rel: "alternate", hrefLang: code, href: ADDRESS + pathOf(code, name) })),
  ];
}

export default function Page({ loaderData }: Route.ComponentProps) {
  const { language, name, article } = loaderData;
  useFocus();
  return (
    <>
      <To className="skip" to="#text"><Say words={language.words} name="skip" /></To>
      {article ? <Docs language={language} name={name} article={article} /> : <Home language={language} />}
      <Taskbar language={language} name={name} />
    </>
  );
}

/** Moves the keyboard and the screen reader to the new page or heading, as a browser does when it loads a page. */
function useFocus() {
  const { key, hash } = useLocation();
  const last = useRef(key);
  useEffect(() => {
    if (last.current === key) return;
    last.current = key;
    const target = (hash && document.getElementById(decodeURIComponent(hash.slice(1)))) || document.querySelector<HTMLElement>("h1")!;
    target.tabIndex = -1;
    target.focus({ preventScroll: true });
  }, [key, hash]);
}
