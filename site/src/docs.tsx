import { Fragment, useEffect, useRef, useState } from "react";
import { Alert, Blocks } from "./article.tsx";
import type { Language } from "./content.server.ts";
import { Icon } from "./icon.tsx";
import { MENU, pathOf, SOURCE } from "./languages.ts";
import type { Block } from "./markdown.ts";
import { plain } from "./markdown.ts";
import { OnThisPage, type PagePart } from "./on-this-page.tsx";
import { Window } from "./window.tsx";
import { Say, To } from "./words.tsx";

const ORDER = MENU.flatMap((group) => group.pages);

type Shown = { title: string; blocks: Block[]; parts: PagePart[]; missing: boolean };

/** A page of the docs: the menu, the text, and the way to the pages before and after it. */
export function Docs({ language, name, article }: { language: Language; name: string; article: Shown }) {
  const { code, words, titles } = language;
  const source = article.missing ? "en" : code;
  const at = ORDER.indexOf(name);
  const near = [{ rel: "prev", word: "previous", name: ORDER[at - 1] }, { rel: "next", word: "next", name: ORDER[at + 1] }].filter((each) => each.name);
  return (
    <main className="wrap">
      <Window title={article.title} className="page">
        <div className="docs">
          <Menu language={language} name={name} />
          <article id="text" lang={source}>
            {article.missing && <div lang={code}><Alert kind="note" words={words}><Say words={words} name="not_translated" /></Alert></div>}
            <h1>{article.title}</h1>
            <Blocks key={code + name} blocks={article.blocks} words={words} />
            <nav className="near">
              {near.map((each) => <To key={each.rel} rel={each.rel} to={pathOf(code, each.name)}><small><Say words={words} name={each.word} /></small>{titles[each.name]}</To>)}
            </nav>
            <p className="edit"><a href={`${SOURCE}/edit/main/site/content/${source}/${name}.md`}><Say words={words} name="edit" /></a></p>
          </article>
          {article.parts.length > 0 && <OnThisPage key={code + name} title={<Say words={words} name="on_this_page" />} parts={article.parts} />}
        </div>
      </Window>
    </main>
  );
}

/** The two parts of the menu, with the word above each. */
const PARTS = [
  { word: "docs", groups: MENU.filter((group) => !isComponent(group.pages[0])) },
  { word: "components", groups: MENU.filter((group) => isComponent(group.pages[0])) },
];
function isComponent(page: string): boolean { return page.startsWith("components/"); }

/** On a small screen, a button opens the menu. It is the same menu on every page, so it stays where the reader has scrolled it, unless the current page is out of sight.
 * The groups fold. Those with components are closed until the reader opens one, or comes to a page in it, and then it stays open. */
function Menu({ language: { code, words, titles }, name }: { language: Language; name: string }) {
  const [open, setOpen] = useState(false);
  const [last, setLast] = useState(name);
  const [unfolded, setUnfolded] = useState(() => MENU.filter((group) => !isComponent(group.pages[0]) || group.pages.includes(name)).map((group) => group.name));
  const fold = (group: string, opens: boolean) => setUnfolded((now) => [...now.filter((each) => each !== group), ...(opens ? [group] : [])]);
  if (last !== name) {
    setLast(name);
    const group = MENU.find((group) => group.pages.includes(name));
    if (group) fold(group.name, true);
  }
  const list = useRef<HTMLDivElement>(null);
  useEffect(() => {
    const menu = list.current!, current = menu.querySelector<HTMLElement>("[aria-current]")!;
    const top = current.offsetTop - menu.scrollTop;
    if (top < 0 || top + current.offsetHeight > menu.clientHeight) menu.scrollTop += top - menu.clientHeight / 2;
  }, [name]);
  return (
    <nav className="menu" aria-label={plain(words.pages)}>
      <button className="open" aria-expanded={open} onClick={() => setOpen(!open)}><Say words={words} name="pages" /></button>
      <div ref={list} onClick={(event) => { if ((event.target as Element).closest("a")) setOpen(false); }}>
        {PARTS.map((part) => (
          <Fragment key={part.word}>
            <h2><Say words={words} name={part.word} /></h2>
            {part.groups.map((group) => (
              <details key={group.name} open={unfolded.includes(group.name)} onToggle={(event) => fold(group.name, event.currentTarget.open)}>
                <summary><h3><Say words={words} name={group.name} /></h3><small>{group.pages.length}</small></summary>
                <ul>
                  {group.pages.map((page) => <li key={page}><To to={pathOf(code, page)} aria-current={page === name ? "page" : undefined}><Icon name={page} />{titles[page]}</To></li>)}
                </ul>
              </details>
            ))}
          </Fragment>
        ))}
      </div>
    </nav>
  );
}
