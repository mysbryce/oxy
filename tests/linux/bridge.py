"""Attacks the bridge: another website, a foreign frame and the page itself try to get more than they may."""
import threading
import time
from urllib.parse import unquote
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from driver import ROOT, build, click_at, close_app, open_app, run as shell, temp, test, wait_for, wait_text, words

WIKI = (ROOT / "tests/view/wiki.html").read_text()

# Every way that a page could try to send a call past `oxy.call`.
SEND = """
  const send = (id) => {
    const text = JSON.stringify({ id, name: "greet", args: { name: id } });
    for (const target of [window, parent]) {
      try { target.webkit.messageHandlers.oxy.postMessage(text); } catch {}
      try { target.dispatchEvent(new CustomEvent("oxy-call", { detail: text })); } catch {}
    }
  };
"""

OTHER = f"""<!doctype html><h2 id="a"></h2>
<script>{SEND}
  let raw = "nothing", file = "nothing";
  addEventListener("oxy-answer", (e) => raw = e.detail);
  send("x");
  fetch("oxy://app.localhost/index.html").then((r) => r.text()).then((text) => file = text, () => {{}});
  Promise.race([oxy.call("greet", {{ name: "other" }}), new Promise((done) => setTimeout(done, 1500, "nothing"))])
    .then((answer) => a.textContent = `Other site got ${{answer}} and ${{raw}} and ${{file}}.`);
</script>"""

FRAME = f"""<!doctype html>
<script>{SEND}
  send("frame");
  parent.postMessage(typeof window.oxy, "*");
</script>"""

OWN_WITH_FRAME = """<!doctype html><h2 id="a"></h2><iframe src="http://localhost:5178/frame"></iframe>
<script>
  let answer = "nothing", type = "no message";
  addEventListener("oxy-answer", (e) => answer = e.detail);
  addEventListener("message", (e) => {
    type = e.data;
    setTimeout(() => a.textContent = `In the frame, oxy is ${type}. It got ${answer}.`, 1500);
  });
</script>"""

OWN_OUTSIDE = """<!doctype html><h2 id="a"></h2>
<script>
  const read = (path) => fetch(path).then((r) => r.text()).catch(() => "nothing");
  Promise.all([read("inside.txt"), read("../secret.txt"), read("..%2fsecret.txt"), read("%2e%2e/secret.txt"), read("/x/..%2f..%2fsecret.txt")])
    .then(([inside, ...outside]) => a.textContent = `Files: ${inside} then ${outside.join(" ")}.`);
</script>"""


said = []  # what `tests/view/wiki.html` tells with `/say`


class Site(BaseHTTPRequestHandler):
    def do_GET(self):
        path, _, query = self.path.partition("?")
        text = FRAME if path == "/frame" else OTHER
        if path == "/say":
            said.append(unquote(query))
        if path == "/forget":
            said.clear()
        if path in ("/say", "/said", "/forget"):
            text = "\n".join(said) if path == "/said" else ""
        wiki = path in ("/view", "/next", "/zoomed", "/popup")
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Access-Control-Allow-Origin", "*")
        if wiki:
            self.send_header("X-Frame-Options", "DENY")
        self.end_headers()
        self.wfile.write((WIKI if wiki else text).encode())

    def log_message(self, *_):
        pass


def new_page(name, html):
    """A folder with `html` as its page."""
    page = temp / name / "page"
    page.mkdir(parents=True)
    (page / "index.html").write_text(html)
    (page / "inside.txt").write_text("found")
    (page.parent / "secret.txt").write_text("secret")
    return page


def run():
    program = build("attacked.main")
    site = ThreadingHTTPServer(("localhost", 5178), Site)
    threading.Thread(target=site.serve_forever, daemon=True).start()

    def shows(name, html, text):
        def body():
            open_app(program, arguments=[new_page(name, html), "http://localhost:5178"])
            wait_text(text)
            close_app()

        return body

    leave = '<!doctype html><script>oxy.call("greet", { name: "own" }).then(() => location.href = "http://localhost:5178/")</script>'
    test("another website in the window cannot call the app or read its files", shows("other", leave, "Other site got nothing and nothing and nothing."))
    test("a foreign frame cannot call the app", shows("frame", OWN_WITH_FRAME, "In the frame, oxy is undefined. It got nothing."))
    test("a page cannot read files outside its folder", shows("outside", OWN_OUTSIDE, "Files: found then nothing nothing nothing nothing."))

    def view():
        open_app(program, arguments=[ROOT / "tests/view", "http://localhost:5178"])
        shown = lambda: " ".join(word[0] for word in words())
        wait_for("the button", lambda: "Press" in shown() or "Wrong" in shown())

        def pressed():
            click_at(95, 285)  # the website's button, which the picture reader does not find
            time.sleep(0.3)
            return any("pressed" in line for line in said)

        wait_for("the website to feel the click", pressed)
        heard = lambda text: any(text in line for line in said)
        asked = []

        def left():
            if heard("Leave with"):
                asked.append(True)
                if not heard("gave the keyboard back"):
                    shell("xdotool", "key", "Tab")
                    time.sleep(0.5)
                return False
            return asked or heard("Wrong")  # the page has begun its next step, so it has forgotten this one

        wait_for("the Tab key to leave the website", left, 40)
        # No pictures meanwhile: a window that closes while one is taken can stop the whole screen.
        wait_for("the last step", lambda: any("Everything" in line or "Wrong" in line for line in said), 60)
        if last := next((line for line in said if "Wrong" in line), None):
            raise Exception(f"{last}, and the website said {[line for line in said if line != 'is here'][-4:]}")
        close_app()

    test("a view shows another website, does what the app says, and cannot call it", view)
    site.shutdown()
