"""Attacks the rules for websites: a page tries every way out, and two servers note what arrives."""
import threading
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from driver import build, close_app, open_app, test, wait_text

LISTED, OTHER = ("127.0.0.1", 5191), ("127.0.0.2", 5192)
# What `oxy dev` shows: a page from a server, with a WebSocket to the same server for its updates.
DEV_PAGE = b"""<!doctype html><h2 id="a"></h2><script>
  new WebSocket("ws://127.0.0.1:5191/own-socket"), fetch("/own-fetch"), fetch("http://127.0.0.2:5192/out", { mode: "no-cors" });
  setTimeout(() => a.textContent = "The page is ready", 1000);
</script>"""
arrived = set()


class Site(BaseHTTPRequestHandler):
    """5191 belongs to a website that the app lists, and 5192 to one that it does not. `/to/x` on the first leads to the second."""

    def do_GET(self):
        arrived.add((self.server.server_address[1], self.path))
        away = self.path.startswith("/to/")
        self.send_response(307 if away else 200)
        if away:
            self.send_header("Location", f"http://127.0.0.2:5192/redirect-{self.path[4:]}")
        body = DEV_PAGE if self.path == "/" else b""
        self.send_header("Access-Control-Allow-Origin", "*")
        self.send_header("Content-Type", "text/html")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    do_POST = do_OPTIONS = do_HEAD = do_GET

    def log_message(self, *_):
        pass


def run():
    program = build("attacked.main")
    sites = [ThreadingHTTPServer(place, Site) for place in (LISTED, OTHER)]
    for site in sites:
        threading.Thread(target=site.serve_forever, daemon=True).start()

    def get_arrived(page, text, *websites):
        arrived.clear()
        open_app(program, arguments=[page, *websites])
        wait_text(text)
        close_app()
        return [{path for port, path in arrived if port == place[1]} for place in (LISTED, OTHER)]

    everything = ("tests/leaks", "Tried everything. Hello, the page that stayed! Files: given refused refused refused refused.")

    def none():
        listed, other = get_arrived(*everything)
        if listed or other:
            raise Exception(f"these got out: {sorted(listed | other)}")

    def some():
        listed, other = get_arrived(*everything, "http://127.0.0.1:5191", "ws://127.0.0.1:5191")
        missing = {"/fetch", "/image", "/script", "/style", "/frame", "/websocket", "/worker-file-fetch", "/to/fetch"} - listed
        if missing or other:
            raise Exception(f"did not reach the listed website: {sorted(missing)}, got out: {sorted(other)}")

    def dev():
        own, other = get_arrived("http://127.0.0.1:5191/", "The page is ready")
        if not {"/own-socket", "/own-fetch"} <= own or other:
            raise Exception(f"reached its own server: {sorted(own)}, got out: {sorted(other)}")

    test("a page reaches no website when the app lists none", none)
    test("a page reaches the websites that the app lists, and no others", some)
    test("a dev server's page reaches its own server, and no other", dev)
    for site in sites:
        site.shutdown()
