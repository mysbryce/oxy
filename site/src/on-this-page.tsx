import { type ReactNode, useLayoutEffect, useRef } from "react";
import { To } from "./words.tsx";

export type PagePart = { id: string; text: string };

/** The names of the headings, with a line beside them. Its blue part goes from the first to the last heading whose text is on the screen, and
 * moves with it. It follows every scroll, so it writes to the elements itself, without React drawing the list again. */
export function OnThisPage({ title, parts }: { title: ReactNode; parts: PagePart[] }) {
  const list = useRef<HTMLUListElement>(null);
  // Not `useEffect`: that would still listen for a moment after the next page has taken the place of the headings.
  useLayoutEffect(() => {
    const names = list.current!;
    const links = [...names.querySelectorAll("a")];
    const article = document.querySelector("article")!, top = document.querySelector(".page > header")!, bar = document.querySelector<HTMLElement>(".taskbar")!;
    const follow = () => {
      const tops = links.map((link) => document.getElementById(link.hash.slice(1))!.getBoundingClientRect().top);
      tops.push(article.getBoundingClientRect().bottom);
      const place = (y: number) => {
        const i = tops.findLastIndex((top) => top <= y);
        if (i < 0) return 0;
        if (i === links.length) return names.offsetHeight;
        return links[i].offsetTop + (links[i].offsetHeight * (y - tops[i])) / (tops[i + 1] - tops[i]);
      };
      const from = place(Math.max(top.getBoundingClientRect().bottom, 0)), to = place(innerHeight - bar.offsetHeight);
      names.style.setProperty("--from", `${from}px`);
      names.style.setProperty("--length", `${to - from}px`);
      for (const link of links) link.classList.toggle("seen", link.offsetTop + link.offsetHeight > from + 1 && link.offsetTop < to - 1);
    };
    addEventListener("scroll", follow, { passive: true });
    addEventListener("resize", follow);
    const size = new ResizeObserver(follow);
    size.observe(article);
    follow();
    const frame = requestAnimationFrame(() => names.classList.add("moves"));
    return () => {
      removeEventListener("scroll", follow);
      removeEventListener("resize", follow);
      size.disconnect();
      cancelAnimationFrame(frame);
    };
  }, []);
  return (
    <aside><div>
      <h2>{title}</h2>
      <ul ref={list}>{parts.map((part) => <li key={part.id}><To to={`#${part.id}`}>{part.text}</To></li>)}</ul>
    </div></aside>
  );
}
