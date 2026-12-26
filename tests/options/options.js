// What the tests of `check`, `zoom`, `own_scripts_only` and `oxy.desktop.is_maximized` look at.
const show = async () => {
  width.textContent = `${innerWidth} wide`;
  size.textContent = (await oxy.call("is_maximized").catch(() => false)) ? "Large window" : "Normal window";
};
addEventListener("resize", show);
show();
maximize.onclick = () => oxy.call("maximize");
larger.onclick = () => oxy.call("larger");
// The field works only after the page has loaded again, a moment later.
note.disabled = !sessionStorage.again;
reload.onclick = () => setTimeout(() => { sessionStorage.again = "yes"; location.reload(); }, 300);
note.oninput = () => { noted.textContent = `Noted ${note.value}`; };
try {
  made.textContent = eval("'eval ran'");
} catch {
  made.textContent = "eval refused";
}
const data = document.createElement("script");
data.src = "data:text/javascript,made.textContent += ', and so did data'";
data.onerror = () => { made.textContent += ", data refused"; };
document.body.append(data);
