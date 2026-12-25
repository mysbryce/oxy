import { type ReactNode, useState } from "react";
import { air, Dots } from "./air.tsx";
import { Colored } from "./article.tsx";
import { colored } from "./code.ts";
import type { Language, Words } from "./content.server.ts";
import { pathOf } from "./languages.ts";
import { plain } from "./markdown.ts";
import { SYSTEMS, useSystem } from "./system.ts";
import { Bar, Window } from "./window.tsx";
import { Say, To } from "./words.tsx";

const SHARED = `pub struct State { count: u64 = 0 }
pub enum Msg { Add, Reset }

fn update(mut s: State, move msg: Msg) {
    match msg {
        .Add => s.count = s.count + 1
        .Reset => s.count = 0
    }
}`;
const VIEW = `o.div(.{}, [
    o.h1("Count: \${s.count}"),
    o.button("Add").onClick(.Add),
    o.button("Reset").onClick(.Reset),
])`;
const PAGE = `oxy.onState((state) => {
  output.textContent = state.count;
});
add.onclick = () => oxy.send("Add");
reset.onclick = () => oxy.send("Reset");`;
const TYPES = `import type { State } from "./oxy";

oxy.onState((state: State) => show(state.tasks));
oxy.send({ Rename: "Ann" });
oxy.send({ Renam: "Ann" });
// error: not assignable to parameter of type 'Msg'`;

const FEATURES = ["desktop", "windows", "safety", "testing", "installers", "updates"];

export function Home({ language: { code, words, titles } }: { language: Language }) {
  const say = (name: string) => <Say words={words} name={name} />;
  return (
    <main>
      <section className="hero">
        <Dots light={air} />
        <div className="wrap">
          <div id="text">
            <h1>{say("home_title")}</h1>
            <p className="sub">{say("home_lead")}</p>
            <p className="muted">{say("home_status")}</p>
            <p className="pick">
              <To className="btn" to={pathOf(code, "first-app")}>{say("home_start")}</To>{" "}
              <To className="btn plain" to={pathOf(code, "install")}>{titles.install}</To>
            </p>
          </div>
          <Stage words={words} />
        </div>
      </section>
      <div className="wrap desk">
        <Window title={say("app_title")} className="wide">
          <p className="pad">{say("app_text")}</p>
          <div className="three">
            <Pane title={say("app_shared")} code={SHARED} language="blood" />
            <Pane title={say("native")} code={VIEW} language="blood" />
            <Pane title={say("webview")} code={PAGE} language="js" />
          </div>
        </Window>
        <Window title={say("components_title")}>
          <p className="pad">{say("components_text")}</p>
          <To className="shot" to={pathOf(code, "components")}><img src="/assets/pictures/home.png" alt={plain(words.components_alt)} width="844" height="346" /></To>
        </Window>
        <Window title={say("types_title")}>
          <p className="pad">{say("types_text")} <To to={pathOf(code, "web-tools")}>{titles["web-tools"]}</To></p>
          <Pane title="App.tsx" code={TYPES} language="ts" />
        </Window>
        <Window title={say("all_title")} className="wide">
          <ul className="features">
            {FEATURES.map((name) => <li key={name}><To to={pathOf(code, name)}>{titles[name]}</To><p>{say(`all_${name}`)}</p></li>)}
          </ul>
        </Window>
        <p className="muted wide"><To to="/llms-full.txt">{say("agents")}</To></p>
      </div>
    </main>
  );
}

function Pane({ title, code, language }: { title: ReactNode; code: string; language: string }) {
  return <div className="pane"><h3>{title}</h3><Colored parts={colored(code, language)} /></div>;
}

const FRONTS = ["native", "webview"] as const;

/** Two windows with the same state. The reader chooses which one is in front. */
function Stage({ words }: { words: Words }) {
  const system = useSystem() ?? "windows";
  const [front, setFront] = useState<(typeof FRONTS)[number]>("native");
  const [sync, setSync] = useState(true);
  return (
    <div className="stage">
      {FRONTS.map((each) => (
        <section key={each} className={`win ${each === front ? "front" : "back"}`} onClick={() => setFront(each)}>
          <Bar><p>Prefs</p></Bar>
          <div className="app" inert={each !== front}>
            <p><span className="muted"><Say words={words} name="front_end" /></span> <Say words={words} name={each} /></p>
            <p><span className="muted"><Say words={words} name="drawn_by" /></span> <span>{SYSTEMS[system][each]}</span></p>
            <button className="switch" role="switch" aria-checked={sync} onClick={() => setSync(!sync)}><Say words={words} name="sync" /><i /></button>
          </div>
        </section>
      ))}
      <fieldset className="seg" id="front">
        <legend><Say words={words} name="front_end" /></legend>
        {FRONTS.map((each) => (
          <label key={each}><input type="radio" name="front" value={each} checked={each === front} onChange={() => setFront(each)} /><span><Say words={words} name={each} /></span></label>
        ))}
      </fieldset>
    </div>
  );
}
