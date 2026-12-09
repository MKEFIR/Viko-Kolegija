(function () {
  var KEY = "tg-settings";
  var DEFAULTS = { mode: "auto", bg: "1", text: "1", accent: "1", size: "2", font: "roboto", motion: "full" , second: "2" };
  var root = document.documentElement;
  var mq = matchMedia("(prefers-color-scheme: dark)");
  var state = Object.assign({}, DEFAULTS);
  try { Object.assign(state, JSON.parse(localStorage.getItem(KEY) || "{}")); } catch (e) {}
 
  function apply() {
    root.dataset.mode = state.mode === "auto" ? (mq.matches ? "dark" : "light") : state.mode;
    ["bg", "text", "accent", "size", "font", "motion" , "second"].forEach(function (k) { root.dataset[k] = state[k]; });
    document.querySelectorAll('input[type="radio"][data-setting], input[type="radio"][name]').forEach(function (r) {
      if (r.name in state) r.checked = state[r.name] === r.value;
    });
  }
  function save() { try { localStorage.setItem(KEY, JSON.stringify(state)); } catch (e) {} }
 
  apply();
  mq.addEventListener("change", function () { if (state.mode === "auto") apply(); });
 
  document.addEventListener("DOMContentLoaded", function () {
    apply(); // sync radio buttons (only exist on the settings page)
    document.addEventListener("change", function (e) {
      var r = e.target;
      if (r.matches('input[type="radio"]') && r.name in state) { state[r.name] = r.value; apply(); save(); }
    });
    var reset = document.getElementById("settings-reset");
    if (reset) reset.addEventListener("click", function () { state = Object.assign({}, DEFAULTS); apply(); save(); });
  });
})();
 