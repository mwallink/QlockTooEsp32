const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const source = fs.readFileSync(path.join(__dirname, "..", "qlocktoo-portal", "src", "app.js"), "utf8");
const timerCode = source.slice(source.indexOf("const timerForm ="), source.indexOf("const marqueeForm ="));
assert(timerCode.startsWith("const timerForm =") && timerCode.length > 0);

const fields = { minutes: { value: "0", max: "39" }, seconds: { value: "0", max: "59" } };
const submit = { disabled: true };
const handlers = {};
const steppers = ["minutes", "seconds"].flatMap((field) => [-1, 1].map((step) => ({
  dataset: { timerField: field, timerStep: String(step) },
  addEventListener(event, handler) { this.handler = handler; },
})));
const timerForm = {
  elements: fields,
  querySelector: () => submit,
  querySelectorAll: () => steppers,
  addEventListener: (event, handler) => { handlers[event] = handler; },
  checkValidity: () => Object.entries(fields).every(([name, field]) =>
    field.value !== "" && Number.isInteger(Number(field.value)) && Number(field.value) >= 0 &&
    Number(field.value) <= (name === "minutes" ? 39 : 59)),
};
const presets = [60, 900, 2340].map((seconds) => ({
  dataset: { timerSeconds: String(seconds) },
  addEventListener(event, handler) { this.handler = handler; },
}));
const requests = [];
const alerts = [];
const timerColors = {
  minute: { h: 0.1, s: 0.2, v: 0.3 },
  second: { h: 0.4, s: 0.5, v: 0.6 },
};
let response = { status: "success" };
const context = {
  document: {
    getElementById: () => timerForm,
    querySelectorAll: (selector) => selector === "[data-timer-seconds]" ? presets : [],
  },
  api: async (route, method, body) => {
    requests.push({ route, method, body });
    if (response instanceof Error) throw response;
    return response;
  },
  ensureTimerPickers: async () => timerColors,
  pickerPayload: (picker) => picker,
  console: { error() {} },
  alert: (message) => alerts.push(message),
};
vm.runInNewContext(timerCode, context);

async function main() {
  const input = (minutes, seconds) => {
    fields.minutes.value = minutes;
    fields.seconds.value = seconds;
    handlers.input();
  };
  input("0", "0");
  assert.equal(submit.disabled, true);
  const step = (field, amount) => steppers.find((button) =>
    button.dataset.timerField === field && Number(button.dataset.timerStep) === amount).handler();
  step("minutes", -1);
  step("seconds", -1);
  assert.equal(fields.minutes.value, "0");
  assert.equal(fields.seconds.value, "0");
  step("minutes", 1);
  step("seconds", 1);
  assert.equal(fields.minutes.value, "1");
  assert.equal(fields.seconds.value, "1");
  assert.equal(submit.disabled, false);
  step("minutes", -1);
  step("seconds", -1);
  assert.equal(submit.disabled, true);
  input("0", "");
  step("seconds", 1);
  assert.equal(fields.seconds.value, "1");
  assert.equal(submit.disabled, false);
  input("38", "59");
  step("minutes", 1);
  step("seconds", 1);
  assert.equal(fields.minutes.value, "38");
  assert.equal(fields.seconds.value, "59");
  input("39", "0");
  step("minutes", 1);
  step("seconds", 1);
  assert.equal(fields.minutes.value, "39");
  assert.equal(fields.seconds.value, "0");
  input("39", "2");
  step("seconds", -1);
  assert.equal(fields.seconds.value, "1");
  assert.equal(submit.disabled, true);
  step("seconds", -1);
  assert.equal(submit.disabled, false);
  input("5", "20");
  assert.equal(submit.disabled, false);
  handlers.submit({ preventDefault() {} });
  await new Promise(setImmediate);
  assert.equal(JSON.stringify(requests.pop()), JSON.stringify({
    route: "timer", method: "POST", body: { seconds: 320, minuteColor: timerColors.minute, secondColor: timerColors.second },
  }));
  for (const [minutes, seconds] of [["39", "1"], ["40", "0"], ["1", "60"], ["", "1"], ["1.5", "0"], ["-1", "0"]]) {
    input(minutes, seconds);
    assert.equal(submit.disabled, true, `${minutes}:${seconds} should be rejected`);
  }
  const count = requests.length;
  handlers.submit({ preventDefault() {} });
  await new Promise(setImmediate);
  assert.equal(requests.length, count);
  input("39", "0");
  assert.equal(submit.disabled, false);
  for (const preset of presets) {
    preset.handler();
    await new Promise(setImmediate);
    const body = requests.pop().body;
    assert.equal(body.seconds, Number(preset.dataset.timerSeconds));
    assert.equal(body.minuteColor, timerColors.minute);
    assert.equal(body.secondColor, timerColors.second);
  }
  response = { status: "invalid duration" };
  presets[0].handler();
  await new Promise(setImmediate);
  assert.deepEqual(alerts, ["Timer starten mislukt"]);
  response = new Error("network unavailable");
  presets[0].handler();
  await new Promise(setImmediate);
  assert.deepEqual(alerts, ["Timer starten mislukt", "Timer starten mislukt"]);

  const pickerCode = source.slice(source.indexOf("let timerPickerPromise ="), source.indexOf("const timerForm ="));
  const pickerContext = {
    api: async () => ({ colorMinutes: { h: 0.25, s: 0.5, v: 0.75 }, colorHour: { h: 0.5, s: 1, v: 0.4 } }),
    document: { getElementById: (id) => id },
    createColorPicker: (id) => ({ id, color: {} }),
  };
  vm.runInNewContext(pickerCode, pickerContext);
  const pickers = await pickerContext.ensureTimerPickers();
  assert.equal(pickers.minute.id, "timer-minute-color");
  assert.equal(JSON.stringify(pickers.minute.color.hsv), JSON.stringify({ h: 90, s: 50, v: 75 }));
  assert.equal(pickers.second.id, "timer-second-color");
  assert.equal(JSON.stringify(pickers.second.color.hsv), JSON.stringify({ h: 180, s: 100, v: 40 }));
  assert.equal(await pickerContext.ensureTimerPickers(), pickers);
  let validClock = false;
  const loadErrors = [];
  const retryContext = {
    api: async () => validClock ? { colorMinutes: { h: 0, s: 0, v: 1 }, colorHour: { h: 0, s: 1, v: 1 } } : {},
    document: { getElementById: (id) => id },
    createColorPicker: (id) => ({ id, color: {} }),
    console: { error() {} },
    alert: (message) => loadErrors.push(message),
  };
  vm.runInNewContext(pickerCode, retryContext);
  await assert.rejects(retryContext.ensureTimerPickers(), /Klokkleuren/);
  assert.deepEqual(loadErrors, ["Timerkleuren laden mislukt"]);
  validClock = true;
  assert.equal((await retryContext.ensureTimerPickers()).minute.id, "timer-minute-color");
  console.log("timer portal: all checks passed");
}

main().catch((error) => { console.error(error); process.exitCode = 1; });
