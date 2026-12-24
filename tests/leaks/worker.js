// A worker from the app's own files. The page gives it the address to try.
const to = location.search.slice(1);
fetch(to + "-fetch", { mode: "no-cors" });
new WebSocket(to.replace("http", "ws") + "-websocket");
