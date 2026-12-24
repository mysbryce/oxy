const root = document.documentElement;
const all = (selector) => [...document.querySelectorAll(selector)];

// The system: it changes how the windows look, and which parts of a page are there. Without this script, all parts are.
const systems = {
  windows: { native: "Direct3D 12", webview: "WebView2" },
  linux: { native: "Vulkan", webview: "WebKitGTK" },
  macos: { native: "Metal", webview: "WKWebView" },
};
const picker = document.querySelector("#os");
function setSystem(name) {
  root.dataset.os = name;
  picker.querySelector(`[value=${name}]`).checked = true;
  all("[data-for]").forEach((part) => (part.hidden = part.dataset.for !== name));
  all("[data-drawn]").forEach((part) => (part.textContent = systems[name][part.dataset.drawn]));
}
picker.hidden = false;
picker.addEventListener("change", (event) => {
  setSystem(event.target.value);
  try { localStorage.setItem("os", event.target.value); } catch {}
});
let saved;
try { saved = localStorage.getItem("os"); } catch {}
setSystem(saved in systems ? saved : /Mac/.test(navigator.userAgent) ? "macos" : /Linux|X11/.test(navigator.userAgent) ? "linux" : "windows");

const icons = new URL("icons.svg", document.currentScript.src);
for (const block of all(".code:not([data-language=text])")) {
  const button = document.createElement("button");
  const show = (name) => {
    button.innerHTML = `<svg class="icon" aria-hidden="true"><use href="${icons}#${name}"/></svg>`;
    button.className = name;
    button.title = button.ariaLabel = root.dataset[name];
  };
  show("copy");
  button.addEventListener("click", async () => {
    await navigator.clipboard.writeText(block.querySelector("code").textContent);
    show("copied");
    setTimeout(() => show("copy"), 1500);
  });
  block.append(button);
}

const menu = document.querySelector(".menu .open");
if (menu) {
  const wide = matchMedia("(min-width: 801px)");
  const fit = () => (menu.hidden = wide.matches);
  wide.addEventListener("change", fit);
  fit();
  menu.addEventListener("click", () => menu.setAttribute("aria-expanded", menu.getAttribute("aria-expanded") !== "true"));
}

// The line beside "On this page". Its blue part goes from the first to the last heading whose text is on the screen, and moves with it.
const names = document.querySelector("aside ul");
if (names) {
  const links = [...names.querySelectorAll("a")];
  const article = document.querySelector("article"), bar = document.querySelector(".taskbar");
  const follow = () => {
    const tops = links.map((link) => document.getElementById(link.hash.slice(1)).getBoundingClientRect().top);
    tops.push(article.getBoundingClientRect().bottom);
    const place = (y) => {
      const i = tops.findLastIndex((top) => top <= y);
      if (i < 0) return 0;
      if (i === links.length) return names.offsetHeight;
      return links[i].offsetTop + (links[i].offsetHeight * (y - tops[i])) / (tops[i + 1] - tops[i]);
    };
    const from = place(0), to = place(innerHeight - bar.offsetHeight);
    names.style.setProperty("--from", `${from}px`);
    names.style.setProperty("--length", `${to - from}px`);
    links.forEach((link) => link.classList.toggle("seen", link.offsetTop + link.offsetHeight > from + 1 && link.offsetTop < to - 1));
  };
  addEventListener("scroll", follow, { passive: true });
  addEventListener("resize", follow);
  new ResizeObserver(follow).observe(article);
}

const languages = document.querySelector(".languages");
document.addEventListener("click", (event) => { if (!languages.contains(event.target)) languages.open = false; });
document.addEventListener("keydown", (event) => { if (event.key === "Escape") languages.open = false; });

// The first page: two windows with the same state, in front of the air above a horizon.
const front = document.querySelector("#front");
if (front) {
  const windows = all(".stage .win");
  const show = (name) => {
    front.querySelector(`[value=${name}]`).checked = true;
    for (const one of windows) {
      const top = one.dataset.front === name;
      one.classList.toggle("front", top);
      one.classList.toggle("back", !top);
      one.querySelector(".app").inert = !top;
    }
  };
  front.hidden = false;
  front.addEventListener("change", (event) => show(event.target.value));
  windows.forEach((one) => one.addEventListener("click", () => show(one.dataset.front)));
  show("native");

  const switches = all(".switch");
  switches.forEach((one) => one.addEventListener("click", () => {
    const on = one.getAttribute("aria-checked") !== "true";
    switches.forEach((each) => each.setAttribute("aria-checked", on));
  }));

  const color = (name) => { const hex = getComputedStyle(root).getPropertyValue(`--${name}`).trim(); return [1, 3, 5].map((i) => parseInt(hex.slice(i, i + 2), 16)); };
  const ramp = ["primary-pressed", "primary", "primary-hover", "accent"].map(color);
  const bayer = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5];
  const air = document.querySelector("#air");
  const paint = () => {
    const w = (air.width = Math.ceil(air.clientWidth / 3)), h = (air.height = Math.ceil(air.clientHeight / 3));
    const context = air.getContext("2d"), image = context.createImageData(w, h);
    const sky = h * (air.clientWidth > 1080 ? 0.17 : 0.07); // in one column, the light stays below the text
    const r = Math.max(w, 300) * 1.1, cx = w * 0.72, cy = h * 0.8 + r;
    for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
      const up = r - Math.hypot(x - cx, y - cy);
      const side = Math.exp(-(((x - cx) / (w * (x < cx ? 0.27 : 0.6))) ** 2));
      const light = up > 0 ? Math.exp(-up / 5) * 0.55 * side : Math.exp(up / sky) * side;
      const level = Math.floor(light * 4 + bayer[(y % 4) * 4 + (x % 4)] / 16 - 0.04);
      if (level > 0) image.data.set([...ramp[Math.min(level, 4) - 1], 255], (y * w + x) * 4);
    }
    context.putImageData(image, 0, 0);
  };
  new ResizeObserver(paint).observe(air);
}
