"""Attacks the bridge: another website, a foreign frame and the page itself try to get more than they may."""
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from driver import build, close_app, open_app, temp, test, wait_text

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


class Site(BaseHTTPRequestHandler):
    def do_GET(self):
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.end_headers()
        self.wfile.write((FRAME if self.path == "/frame" else OTHER).encode())

    def log_message(self, *_):
        pass


def new_page(name, html):
    """A folder that the webview example takes for the repository, with `html` as its page."""
    page = temp / name / "examples/webview/page"
    page.mkdir(parents=True)
    (page / "index.html").write_text(html)
    (page / "inside.txt").write_text("found")
    (page.parent / "secret.txt").write_text("secret")
    return temp / name


def run():
    program = build("webview.main")
    site = ThreadingHTTPServer(("localhost", 5178), Site)
    threading.Thread(target=site.serve_forever, daemon=True).start()

    def shows(name, html, text):
        def body():
            open_app(program, new_page(name, html))
            wait_text(text)
            close_app()

        return body

    leave = '<!doctype html><script>oxy.call("greet", { name: "own" }).then(() => location.href = "http://localhost:5178/")</script>'
    test("another website in the window cannot call the app or read its files", shows("other", leave, "Other site got nothing and nothing and nothing."))
    test("a foreign frame cannot call the app", shows("frame", OWN_WITH_FRAME, "In the frame, oxy is undefined. It got nothing."))
    test("a page cannot read files outside its folder", shows("outside", OWN_OUTSIDE, "Files: found then nothing nothing nothing nothing."))
    site.shutdown()
