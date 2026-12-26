// Uses the finished website in `out/client` in a real browser: `npm run build && npm run test:browser`.
import assert from "node:assert/strict";
import { once } from "node:events";
import { existsSync, globSync, readFileSync, statSync } from "node:fs";
import { createServer } from "node:http";
import { after, test } from "node:test";
import { type BrowserContextOptions, chromium, type Page } from "playwright";
import { ORDER } from "./src/content.server.ts";
import { ADDRESS, LANGUAGES, pathOf } from "./src/languages.ts";

const TYPES: Record<string, string> = { json: "application/json", html: "text/html; charset=utf-8", js: "text/javascript", css: "text/css", svg: "image/svg+xml", png: "image/png", woff2: "font/woff2", txt: "text/plain; charset=utf-8" };

// As GitHub Pages does it: `/first-app` shows `first-app.html`, also when there is a folder with that name. Another folder gets a slash, and anything else is `404.html`.
const server = createServer((request, response) => {
  const path = new URL(request.url!, "http://x").pathname;
  let file = `out/client${path}`;
  if (path.endsWith("/")) file += "index.html";
  else if ((!existsSync(file) || statSync(file).isDirectory()) && existsSync(`${file}.html`)) file += ".html";
  else if (existsSync(file) && statSync(file).isDirectory()) return void response.writeHead(301, { Location: `${path}/` }).end();
  const there = existsSync(file);
  if (!there) file = "out/client/404.html";
  response.writeHead(there ? 200 : 404, { "Content-Type": TYPES[file.split(".").pop()!] ?? "application/octet-stream", "Cache-Control": "max-age=600" }).end(readFileSync(file));
}).listen(0, "127.0.0.1");
await once(server, "listening");
const { port } = server.address() as { port: number };
const SITE = `http://127.0.0.1:${port}`;
const browser = await chromium.launch();
after(async () => { await browser.close(); server.close(); });

/** A test in a new browser window. Without `mayFail`, it fails when the page writes a mistake to the console, as React does when its page is not the one from the file. */
function check(name: string, body: (page: Page) => Promise<void>, { mayFail = false, ...options }: BrowserContextOptions & { mayFail?: boolean } = {}) {
  test(name, async () => {
    const context = await browser.newContext({ viewport: { width: 1400, height: 900 }, reducedMotion: "reduce", userAgent: "Linux", baseURL: SITE, ...options });
    const page = await context.newPage();
    page.setDefaultTimeout(8000);
    const mistakes: string[] = [];
    page.on("console", (message) => { if (["error", "warning"].includes(message.type())) mistakes.push(message.text()); });
    page.on("pageerror", (error) => mistakes.push(String(error)));
    await body(page);
    if (!mayFail) assert.deepEqual(mistakes.filter((text) => !text.includes("status of 404")), []);
    await context.close();
  });
}
const heading = (page: Page, text: string) => page.locator("article h1", { hasText: text }).waitFor();
/** Something that is gone when the browser loads the website again. */
const mark = (page: Page) => page.evaluate(() => { Object.assign(window, { mark: true }); Object.assign(document.querySelector(".menu > div")!, { mark: true }); });
const marked = (page: Page) => page.evaluate(() => "mark" in window && "mark" in document.querySelector(".menu > div")!);

test("every page in every language is a finished file", () => {
  const icons = new Set([...readFileSync("src/icons.svg", "utf8").matchAll(/<symbol id="([^"]+)"/g)].map((found) => found[1]));
  const wrong = [];
  for (const code of LANGUAGES) for (const name of ["index", ...ORDER]) {
    const path = pathOf(code, name);
    const html = readFileSync(`out/client${path}${name === "index" ? "index" : ""}.html`, "utf8");
    for (const part of [`<html lang="${code}"`, `rel="canonical" href="${ADDRESS}${path}"`, `property="og:image" content="${ADDRESS}/assets/banner`, "<h1>", 'name="description" content="']) if (!html.includes(part)) wrong.push(`${path}: no ${part}`);
    for (const [, word] of html.matchAll(/>\[(\w+)\]</g)) wrong.push(`${path}: the word ${word} is missing`);
    for (const [, icon] of html.matchAll(/href="#(icon-[^"]+)"/g)) if (!icons.has(icon)) wrong.push(`${path}: there is no ${icon}`);
  }
  assert.deepEqual(wrong, []);
  assert.equal(globSync("out/client/**/*.html").length, LANGUAGES.length * (ORDER.length + 1) + 1); // and 404.html
});

test("AI agents get the list of the pages, and all of them in one file", () => {
  const [list, all] = ["llms.txt", "llms-full.txt"].map((name) => readFileSync(`out/client/${name}`, "utf8"));
  assert.deepEqual([...list.matchAll(/^- \[.+?\]\((.+?)\): ./gm)].map((found) => found[1]), ORDER.map((name) => `${ADDRESS}/${name}`));
  for (const name of ORDER) assert.ok(all.includes(readFileSync(`content/en/${name}.md`, "utf8").replaceAll("\r\n", "\n").trim()), name);
});

check("the menu changes the page without loading the website again", async (page) => {
  await page.goto("/install");
  await mark(page);
  await page.click(".menu a[href='/first-app']");
  await heading(page, "Your first app");
  assert.equal(await page.title(), "Your first app · Oxy");
  assert.equal(await page.getAttribute("link[rel=canonical]", "href"), "https://oxy.bloodpkgs.org/first-app");
  await page.evaluate(() => scrollTo(0, 900));
  await page.click(".menu a[href='/messages']"); // it is always on the screen, so nothing scrolls to it
  await heading(page, "State and messages");
  assert.equal(await page.evaluate(() => scrollY), 0);
  assert.equal(await page.textContent(".menu [aria-current]"), "State and messages");
  await page.goBack();
  await heading(page, "Your first app");
  await page.waitForFunction(() => scrollY === 900);
  assert.ok(await marked(page));
});

check("a link to a heading goes there, also after a change of page", async (page) => {
  const go = async (link: string) => {
    await page.click(link);
    const id = (await page.getAttribute(link, "href"))!.split("#")[1];
    await page.waitForFunction((id) => { const top = document.getElementById(id)!.getBoundingClientRect().top; return top >= 0 && top < 120 && document.activeElement?.id === id; }, id);
  };
  await page.goto("/first-app");
  await go("aside li:nth-child(3) a");
  await go("aside li:nth-child(2) a");
  await page.click(".menu a[href='/components']");
  await heading(page, "Components");
  assert.equal(await page.evaluate(() => scrollY), 0);
  await go("aside li:nth-child(2) a");
});

check("the keyboard goes to the new page, and the menu shows where that is", async (page) => {
  await page.goto("/install");
  for (const name of ORDER.slice(1)) {
    await page.focus(".near [rel=next]");
    await page.keyboard.press("Enter");
    await page.waitForURL(`/${name}`);
    await page.waitForFunction(() => document.activeElement?.tagName === "H1" && scrollY === 0);
    assert.ok(await page.evaluate(() => {
      const menu = document.querySelector(".menu > div")!.getBoundingClientRect(), current = document.querySelector(".menu [aria-current]")!.getBoundingClientRect();
      return current.top >= menu.top && current.bottom <= menu.bottom;
    }), name);
  }
}, { viewport: { width: 1400, height: 650 } });

check("after the network has failed, the reader can load the page again and go back", async (page) => {
  await page.goto("/");
  await page.check("#os [value=macos]", { force: true });
  await page.route("**/*.data", (route) => route.abort());
  await page.route("**/first-app", (route) => route.fulfill({ path: "out/client/404.html", contentType: "text/html" }));
  await page.click(".pick .btn");
  await page.locator("h1", { hasText: "This page did not load" }).waitFor();
  assert.equal(await page.getAttribute("html", "data-os"), "macos");
  await page.unrouteAll();
  await page.click(".lost .btn");
  await heading(page, "Your first app");
  await page.waitForFunction(() => "__reactRouterDataRouter" in window); // before that, nobody listens to the button of the browser
  await page.goBack();
  await page.locator(".stage").getByText("Metal").waitFor();
  assert.ok(await page.isChecked("#os [value=macos]"));
}, { mayFail: true });

check("the Thai font is there before the reader chooses Thai", async (page) => {
  const font = page.waitForRequest(/Anuphan/);
  await page.goto("/install");
  await font;
});

check("another language shows the same page at the same place", async (page) => {
  await page.goto("/first-app");
  await mark(page);
  await page.evaluate(() => scrollTo(0, 900));
  await page.click(".languages summary");
  await page.click(".languages a[lang=th]");
  await page.waitForURL("/th/first-app");
  await page.waitForFunction(() => document.documentElement.lang === "th");
  assert.ok(await marked(page));
  assert.ok(await page.evaluate(() => scrollY > 800 && !document.querySelector<HTMLDetailsElement>(".languages")!.open));
  await page.click(".brand");
  await page.locator(".hero").waitFor();
  assert.equal(page.url(), `${SITE}/th/`);
});

check("a card leads to the page of a component, and its pictures are sharp and hold their place", async (page) => {
  await page.goto("/th/components");
  await mark(page);
  assert.equal(await page.locator(".cards a").count(), ORDER.filter((name) => name.startsWith("components/")).length);
  await page.click(".cards a[href='/th/components/dialog']");
  await heading(page, "Dialog");
  assert.ok(await marked(page));
  assert.equal(new URL(page.url()).pathname, "/th/components/dialog");
  assert.ok(await page.locator(".menu [aria-current]", { hasText: "Dialog" }).evaluate((link) => { const [a, b] = [link, link.closest("div")!].map((each) => each.getBoundingClientRect()); return a.top >= b.top && a.bottom <= b.bottom; }));
  const picture = page.locator(".example img").first();
  const { width, height } = (await picture.boundingBox())!;
  await picture.evaluate((img: HTMLImageElement) => img.decode());
  const [wide, high] = await picture.evaluate((img: HTMLImageElement) => [img.naturalWidth, img.naturalHeight]);
  assert.ok(wide >= width * 2 && Math.abs(wide / high - width / height) < 0.02, `${wide} x ${high} in ${width} x ${height}`);
  await page.click("article td a[href='/th/components/drawer']");
  await heading(page, "Drawer");
  await page.goto("/components/button.html");
  await heading(page, "Button");
});

check("the groups of the menu fold, and one opens when the reader comes to a page in it", async (page) => {
  const open = () => page.locator(".menu details").evaluateAll((all) => all.map((each) => (each as HTMLDetailsElement).open));
  const docs = Array(5).fill(true);
  await page.goto("/components");
  assert.deepEqual(await open(), [...docs, false, false, false, false, false]);
  await page.click(".menu summary:has-text('Forms')");
  await page.click(".menu summary:has-text('Webview apps')");
  await page.click(".cards a[href='/components/card']");
  await heading(page, "Card");
  assert.deepEqual(await open(), [true, true, false, true, true, false, true, false, true, false]);
  await page.click(".menu summary:has-text('Content')");
  await page.click("[rel=next]");
  await heading(page, "Item");
  assert.deepEqual((await open())[8], true);
  await page.goto("/components/tabs");
  assert.deepEqual(await open(), [...docs, false, false, true, false, false]);
});

check("addresses from the old website still work", async (page) => {
  for (const [old, now] of [["/first-app.html#run-it", "/first-app#run-it"], ["/th/style.html", "/th/style"], ["/th/index.html", "/th/"], ["/index.html", "/"]]) {
    await page.goto(old);
    await page.waitForURL(now);
    await page.locator("#text h1").waitFor();
  }
});

check("a page that does not exist says so in the reader's language, and leads back", async (page) => {
  for (const [path, title, home] of [["/nothing", "There is no such page", "/"], ["/th/components/nothing", "ไม่มีหน้านี้", "/th/"]] as const) {
    assert.equal((await page.goto(path))!.status(), 404);
    await page.locator("h1", { hasText: title }).waitFor();
    await page.locator("header code", { hasText: path }).waitFor();
    assert.equal(await page.locator("html").getAttribute("lang"), path.startsWith("/th") ? "th" : "en");
    await page.locator(".lost canvas").waitFor();
    await page.locator(".lost .btn").first().click();
    await page.waitForURL(home);
    await page.locator(".hero h1").waitFor();
  }
});

check("a page whose text does not come is loaded again as a whole", async (page) => {
  for (const wrong of ["404", "offline"]) {
    await page.goto("/install");
    await page.route("**/showcase.data*", (route) => (wrong === "404" ? route.fulfill({ status: 404, body: "" }) : route.abort()));
    await page.click('.menu a[href="/showcase"]');
    await heading(page, "Showcase");
    await page.unroute("**/showcase.data*");
  }
}, { mayFail: true });

check("the reader's system stays, and shows its own parts", async (page) => {
  await page.goto("/install");
  for (const [system, other] of [["windows", "linux"], ["linux", "windows"]]) {
    await page.check(`#os [value=${system}]`, { force: true });
    await page.waitForFunction((chosen) => localStorage.getItem("os") === chosen, system);
    await page.reload();
    await page.locator(`#os [value=${system}]:checked`).waitFor({ state: "attached" });
    assert.ok(await page.locator(`[data-for=${system}]`).first().isVisible());
    assert.ok(await page.locator(`[data-for=${other}]`).first().isHidden());
  }
});

check("the first page shows one state in two windows", async (page) => {
  await page.goto("/");
  await page.click(".stage .front .switch");
  await page.locator(".stage .back").click({ position: { x: 340, y: 20 } });
  assert.equal(await page.locator(".stage .front").getByText("Webview").count(), 1);
  assert.equal(await page.getAttribute(".stage .front .switch", "aria-checked"), "false");
});

check("the button copies the code", async (page) => {
  await page.goto("/install");
  await page.locator(".code .copy").first().click();
  await page.locator(".code .copied").waitFor();
  assert.equal(await page.evaluate(() => navigator.clipboard.readText()), await page.locator(".code:has(.copied) pre").textContent());
}, { permissions: ["clipboard-read", "clipboard-write"] });

check("the menu on a phone opens, and closes after a choice", async (page) => {
  await page.goto("/install");
  const style = page.locator(".menu a[href='/style']");
  assert.ok(await style.isHidden());
  await page.click(".menu .open");
  await style.click();
  await heading(page, "Style a native window");
  assert.ok(await style.isHidden());
}, { viewport: { width: 390, height: 800 } });

check("the line beside the headings follows the text", async (page) => {
  await page.goto("/install");
  const [first, last] = [page.locator("aside a").first(), page.locator("aside a").last()];
  await first.and(page.locator(".seen")).waitFor();
  assert.equal(await last.getAttribute("class") || "", "");
  await page.evaluate(() => scrollTo(0, document.body.scrollHeight));
  await last.and(page.locator(".seen")).waitFor();
  assert.equal(await first.and(page.locator(".seen")).count(), 0);
});

check("the text is there without JavaScript", async (page) => {
  await page.goto("/ja/style");
  assert.ok((await page.textContent("article"))!.length > 1000);
}, { javaScriptEnabled: false });

const search = (page: Page) => page.getByRole("combobox", { name: "Search" });

check("the search opens a page at the right heading", async (page) => {
  await page.goto("/install");
  await mark(page);
  await page.click(".find");
  await search(page).fill("tray");
  const first = page.getByRole("option").first();
  await first.waitFor();
  assert.equal(await first.locator("mark").first().textContent().then((text) => text!.toLowerCase()), "tray");
  const place = await first.locator("a").getAttribute("href");
  await search(page).press("Enter");
  await page.waitForURL(SITE + place);
  await page.waitForFunction(() => document.activeElement!.id === decodeURIComponent(location.hash.slice(1)));
  assert.ok(await search(page).isHidden());
  assert.ok(await marked(page));
});

check("the search works with the keyboard, in the reader's language", async (page) => {
  await page.goto("/th/install");
  await page.locator(".find").focus();
  const field = page.getByRole("combobox");
  // The page listens to the keys only after its script has run.
  for (let i = 0; i < 20 && !await field.isVisible(); i++) await page.keyboard.press("Control+k"), await page.waitForTimeout(300);
  await field.fill("หน้าต่าง");
  const options = page.getByRole("option");
  await options.nth(2).waitFor();
  const chosen = () => page.locator("[aria-selected=true]").getAttribute("id");
  assert.equal(await chosen(), "found-0");
  await field.press("ArrowDown");
  assert.equal(await chosen(), "found-1");
  assert.equal(await field.getAttribute("aria-activedescendant"), "found-1");
  await field.press("ArrowUp");
  await field.press("ArrowUp");
  assert.equal(await chosen(), `found-${await options.count() - 1}`);
  await field.fill("หน้าต่าง zzz");
  await page.getByRole("status").getByText("ไม่พบอะไรเลย").waitFor();
  await field.press("Enter");
  await field.press("Escape");
  assert.ok(await field.isHidden());
  assert.ok(await page.evaluate(() => document.activeElement!.className === "find" && location.pathname === "/th/install"));
  await page.keyboard.press("Control+k");
  assert.equal(await field.inputValue(), "");
  await field.fill("หน้าต่าง");
  await options.nth(1).click();
  await page.waitForURL(/\/th\/(?!install)/);
});

check("the search says when it cannot load, and tries again", async (page) => {
  await page.route("**/search.json", (route) => route.abort());
  await page.goto("/");
  await page.click(".find");
  await page.getByText("The search could not load.").waitFor();
  await page.mouse.click(5, 5);
  assert.ok(await search(page).isHidden());
  await page.unroute("**/search.json");
  await page.click(".find");
  await search(page).fill("install");
  await page.getByRole("option").first().waitFor();
  assert.equal(await page.getByText("The search could not load.").count(), 0);
}, { mayFail: true });

check("the search fits on a phone", async (page) => {
  await page.goto("/es/style");
  await page.click(".find");
  await page.getByRole("combobox").fill("color");
  await page.getByRole("option").first().waitFor();
  assert.ok(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth && document.querySelector("dialog")!.getBoundingClientRect().right <= innerWidth));
}, { viewport: { width: 390, height: 700 } });
