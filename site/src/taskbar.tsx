import { useEffect, useRef } from "react";
import { Link } from "react-router";
import type { Language } from "./content.server.ts";
import { Icon } from "./icon.tsx";
import { pathOf, SOURCE } from "./languages.ts";
import { plain } from "./markdown.ts";
import { Search } from "./search.tsx";
import { setSystem, SYSTEMS, type System, useSystem } from "./system.ts";
import { Say, To } from "./words.tsx";

/** The bar at the bottom of the screen. */
export function Taskbar({ language, name }: { language: Language; name: string }) {
  const { code, words } = language;
  const system = useSystem();
  return (
    <div className="taskbar">
      <To className="brand" to={pathOf(code, "index")}>
        <svg viewBox="0 0 74 46" aria-hidden="true"><circle cx="51" cy="23" r="23" fill="var(--primary-hover)" /><circle cx="23" cy="23" r="23" fill="currentColor" /></svg>Oxy
      </To>
      <nav aria-label="Oxy">
        <To to={pathOf(code, "install")}><Say words={words} name="docs" /></To>
        <To to={pathOf(code, "components")}><Say words={words} name="components" /></To>
        <a href={SOURCE}><Say words={words} name="source" /></a>
      </nav>
      <Search key={code} language={language} />
      <fieldset className="seg" id="os">
        <legend><Say words={words} name="system" /></legend>
        {(Object.keys(SYSTEMS) as System[]).map((each) => (
          <label key={each}>
            <input type="radio" name="os" value={each} checked={each === system} onChange={() => setSystem(each)} />
            <span><Icon name={`os-${each}`} />{SYSTEMS[each].name}</span>
          </label>
        ))}
      </fieldset>
      <Languages language={language} name={name} />
    </div>
  );
}

/** The same page in the other languages. */
function Languages({ language: { code, words, languages }, name }: { language: Language; name: string }) {
  const list = useRef<HTMLDetailsElement>(null);
  useEffect(() => {
    const close = (event: Event) => {
      const elsewhere = event instanceof KeyboardEvent ? event.key === "Escape" : !list.current?.contains(event.target as Node);
      if (elsewhere && list.current) list.current.open = false;
    };
    document.addEventListener("click", close);
    document.addEventListener("keydown", close);
    return () => {
      document.removeEventListener("click", close);
      document.removeEventListener("keydown", close);
    };
  }, []);
  return (
    <details className="languages" ref={list}>
      <summary aria-label={`${plain(words.language)}: ${plain(words.name)}`}><Say words={words} name="name" /></summary>
      <ul>
        {languages.map((other) => (
          <li key={other.code}>
            <Link lang={other.code} to={pathOf(other.code, name)} aria-current={other.code === code || undefined} prefetch="intent" preventScrollReset onClick={() => { list.current!.open = false; }}>{other.name}</Link>
          </li>
        ))}
      </ul>
    </details>
  );
}
