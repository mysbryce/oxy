import { type KeyboardEvent, useEffect, useRef, useState } from "react";
import { Link } from "react-router";
import type { Language } from "./content.server.ts";
import { type Entry, find, patternOf } from "./find.ts";
import { Icon } from "./icon.tsx";
import { pathOf } from "./languages.ts";
import { plain } from "./markdown.ts";
import { useSystem } from "./system.ts";
import { Say } from "./words.tsx";

/** The search in the bar, which Ctrl+K opens too. The texts of all pages load when it opens for the first time. */
export function Search({ language: { code, words } }: { language: Language }) {
  const dialog = useRef<HTMLDialogElement>(null);
  const [query, setQuery] = useState("");
  const [at, setAt] = useState(0);
  const [entries, setEntries] = useState<Entry[]>();
  const [failed, setFailed] = useState(false);
  const mac = useSystem() === "macos";
  const found = find(entries ?? [], query);

  const open = () => {
    if (dialog.current!.open) return;
    look("");
    setFailed(false);
    dialog.current!.showModal();
    if (entries) return;
    fetch(`${pathOf(code, "search")}.json`)
      .then((answer) => (answer.ok ? answer.json() : Promise.reject(answer.status)))
      .then(setEntries)
      .catch(() => setFailed(true));
  };
  const look = (text: string) => { setQuery(text); setAt(0); };

  useEffect(() => {
    const press = (event: globalThis.KeyboardEvent) => {
      // `code` is the place of the key, for keyboards with other letters.
      if (!(event.ctrlKey || event.metaKey) || event.altKey || event.shiftKey || (event.key !== "k" && event.code !== "KeyK")) return;
      event.preventDefault();
      open();
    };
    document.addEventListener("keydown", press);
    return () => document.removeEventListener("keydown", press);
  });
  useEffect(() => { dialog.current!.querySelector("[aria-selected=true]")?.scrollIntoView({ block: "nearest" }); }, [at, query]);

  const move = (event: KeyboardEvent) => {
    if (event.nativeEvent.isComposing || !found.length) return;
    if (event.key === "ArrowDown") setAt((at + 1) % found.length);
    else if (event.key === "ArrowUp") setAt((at + found.length - 1) % found.length);
    else if (event.key === "Enter") dialog.current!.querySelector<HTMLElement>("[aria-selected=true] a")!.click();
    else return;
    event.preventDefault();
  };

  return (
    <>
      <button className="find" aria-haspopup="dialog" aria-keyshortcuts="Control+K Meta+K" aria-label={plain(words.search)} onClick={open}>
        <Icon name="search" /><span><Say words={words} name="search" /></span><kbd>{mac ? "⌘ K" : "Ctrl K"}</kbd>
      </button>
      <dialog ref={dialog} className="search" aria-label={plain(words.search)} onClick={(event) => { if (event.target === event.currentTarget) event.currentTarget.close(); }}>
        <div>
          <label>
            <Icon name="search" />
            <input role="combobox" aria-expanded={found.length > 0} aria-controls="found" aria-autocomplete="list" aria-activedescendant={found.length ? `found-${at}` : undefined} aria-label={plain(words.search)} placeholder={plain(words.search_hint)} autoComplete="off" spellCheck={false} enterKeyHint="go" value={query} onChange={(event) => look(event.target.value)} onKeyDown={move} />
          </label>
          <ul id="found" role="listbox" aria-label={plain(words.search)} onClick={() => dialog.current!.close()}>
            {found.map((each, i) => (
              <li key={each.to} id={`found-${i}`} role="option" aria-selected={i === at} onPointerMove={() => setAt(i)}>
                <Link to={each.to} tabIndex={-1}>
                  <b><Marked text={each.heading} query={query} /></b>
                  {each.heading !== each.page && <small>{each.page}</small>}
                  <span><Marked text={each.near} query={query} /></span>
                </Link>
              </li>
            ))}
          </ul>
          <p role="status">{failed && !entries ? <Say words={words} name="search_failed" /> : entries && query.trim() && !found.length && <Say words={words} name="search_nothing" />}</p>
        </div>
      </dialog>
    </>
  );
}

/** A text in which the words that the reader looks for stand out. */
function Marked({ text, query }: { text: string; query: string }) {
  const pattern = patternOf(query);
  return pattern ? text.split(pattern).map((part, i) => (i % 2 ? <mark key={i}>{part}</mark> : part)) : text;
}
