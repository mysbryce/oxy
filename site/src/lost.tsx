import { useEffect, useState } from "react";
import { useLocation } from "react-router";
import { air, Dots } from "./air.tsx";
import { type Code, LANGUAGES, pathOf, placeOf } from "./languages.ts";
import { inline, plain } from "./markdown.ts";
import { Taskbar } from "./taskbar.tsx";
import { Window } from "./window.tsx";
import { Say, To } from "./words.tsx";

/** The words of every language, because nobody knows before which one this page needs. */
const WORDS = import.meta.glob<Record<string, string>>("../content/*/words.json", { eager: true, import: "default" });
const wordsOf = (code: Code) => WORDS[`../content/${code}/words.json`]!;

/** The page for an address that does not exist, and for a page that did not load. */
export default function Lost({ missing }: { missing: boolean }) {
  const { pathname } = useLocation();
  const { code } = placeOf(pathname);
  const words = Object.fromEntries(Object.entries(wordsOf(code)).map(([name, text]) => [name, inline(text)]));
  const language = { code, words, titles: {}, languages: LANGUAGES.map((other) => ({ code: other, name: wordsOf(other).name! })) };
  const what = missing ? "lost" : "broken";
  const [ready, setReady] = useState(false);
  useEffect(() => { document.fonts.load(FONT(100)).finally(() => setReady(true)); }, []);
  return (
    <>
      <title>{`${plain(words[`${what}_title`]!)} · Oxy`}</title>
      <main className="lost" id="text">
        {ready && <Dots light={missing ? number : air} />}
        <Window title={<code>{decode(pathname)}</code>}>
          <div className="pad">
            <h1><Say words={words} name={`${what}_title`} /></h1>
            <p><Say words={words} name={`${what}_text`} /></p>
            <p className="cta">
              {missing ? <To className="btn" to={pathOf(code, "index")}><Say words={words} name="lost_home" /></To> : <button className="btn" onClick={() => location.reload()}><Say words={words} name="broken_again" /></button>}
              <To className="btn plain" to={pathOf(code, missing ? "install" : "index")}><Say words={words} name={missing ? "docs" : "lost_home"} /></To>
            </p>
          </div>
        </Window>
      </main>
      <Taskbar language={language} name="index" />
    </>
  );
}

function decode(path: string): string {
  try { return decodeURI(path); } catch { return path; }
}

const FONT = (size: number) => `600 ${size}px Geist, sans-serif`;

/** A large 404 that comes up from the horizon. */
function number(w: number, h: number, wide: boolean) {
  const canvas = new OffscreenCanvas(w, h), context = canvas.getContext("2d")!;
  const bottom = document.querySelector<HTMLElement>(".lost .win")!.offsetTop / 3 + 3; // the window stands in front of its feet
  const size = Math.min(w * 0.5, bottom * 1.2);
  context.font = FONT(size);
  context.textAlign = "center";
  context.fillText("404", w / 2, bottom);
  const shape = context.getImageData(0, 0, w, h).data, sky = air(w, h, wide), top = bottom - size * 0.72;
  return (x: number, y: number) => Math.max(sky(x, y), (shape[(y * w + x) * 4 + 3]! / 255) * (0.12 + 0.8 * ((y - top) / (bottom - top)) ** 1.4));
}
