// Does everything that `oxy.webview.View` can do. The website in it, `wiki.html`, tells the test's server what it sees.
const site = "http://localhost:5178", told = document.querySelector("#told"), box = document.querySelector("#box");
const pause = (ms) => new Promise((done) => setTimeout(done, ms));
const said = async () => (await (await fetch(`${site}/said`)).text()).split("\n");
const hears = async (want, tries = 80) => {
  let all = [];
  for (let i = 0; i < tries; i++) {
    all = await said();
    if (all.some((line) => line.includes(want))) return;
    await pause(100);
  }
  throw new Error(`"${want}" never came, only ${all.filter((line) => line !== "is here").slice(-4).join(", ")}`);
};
const forget = () => fetch(`${site}/forget`);
const place = () => oxy.call("open", box.getBoundingClientRect());
// The website says "is here" all the time. On a busy computer it can take a moment to close.
const silence = async (what) => {
  for (let i = 0; i < 8; i++) {
    await forget(), await pause(1000);
    if (!(await said()).includes("is here")) return;
  }
  throw new Error(what);
};
const steps = async () => {
  if (oxy.window === "second") { // it only opens the view, and closes with it
    box.style.width = "200px";
    await place();
    return "The view is in this window";
  }
  if (sessionStorage.reloaded) { // the page has loaded again, so its view has closed
    await silence("the view is still there");
    return "Everything worked";
  }
  await forget();
  await place(), await hears("loaded /view 300 x 200, oxy is undefined and got nothing");
  await oxy.call("view", "scroll"), await hears("scrolled to 700 in /view");
  // The second load takes the place of the first one, and the scrolling waits for it.
  oxy.call("go", `${site}/view`), oxy.call("go", `${site}/next?${encodeURIComponent(location.href)}`), oxy.call("view", "scroll");
  await hears("loaded /next 300 x 200"), await hears("scrolled to 700 in /next");
  for (const bad of ["http://localhost:5179/", "https://example.com/", "file:///etc/passwd", "javascript:alert(1)", "about:blank", location.href]) {
    const answer = await oxy.call("go", bad).catch((error) => error.message);
    if (!String(answer).includes("BadWebsite")) throw new Error(`${bad} was ${answer}`);
  }
  await hears("stayed"); // it has tried to go to other places
  told.textContent = "Press the button"; // the test does this
  await hears("pressed", 300), await pause(1500);
  if ((await said()).some((line) => line.includes("/popup"))) throw new Error("the website has opened a window");
  await forget(), await oxy.call("view", "hide"), await hears("is hidden");
  await oxy.call("view", "show"), await hears("is visible");
  await oxy.call("view", "zoom");
  for (let i = 0; i < 50 && innerWidth > 600; i++) await pause(100);
  await oxy.call("go", `${site}/zoomed`), await hears("loaded /zoomed 300 x 200"); // as large as before in its own pixels
  await place(), await hears("loaded /view 300 x 200"), await oxy.call("view", "focus"), await hears("has the keyboard");
  let back = false; // the test may press once more than it has to, and then the page loses the keyboard again
  addEventListener("focus", () => back = true, { once: true });
  await forget(), tell("Leave with the Tab key"); // the test presses it
  await hears("gave the keyboard back", 300);
  for (let i = 0; i < 50 && !back; i++) await pause(100);
  if (!back) throw new Error("the page did not get the keyboard from the view");
  told.textContent = "Goes on";
  await oxy.call("view", "close"), await silence("the view did not close");
  place(), await oxy.call("view", "close"), await silence("a view that closed while it still opened is there");
  await oxy.call("view", "second"), await hears("loaded /view 200 x 200");
  await oxy.call("view", "no second"), await silence("the view did not close with its window");
  await place(), await hears("loaded /view");
  sessionStorage.reloaded = "yes";
  location.reload();
  return "Loads again";
};
const tell = (text) => { told.textContent = text, fetch(`${site}/say?${encodeURIComponent(text)}`); };
steps().then(tell, (error) => tell(`Wrong: ${error.message}`));
