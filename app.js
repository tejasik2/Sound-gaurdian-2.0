const $ = (selector) => document.querySelector(selector);
let staticMode = location.hostname.endsWith("github.io");

async function getJson(url, options) {
  const response = await fetch(url, options);
  if (!response.ok) throw new Error(`Request failed: ${response.status}`);
  return response.json();
}

function renderMessages(messages, isSnapshot) {
  const container = $("#messages");
  container.replaceChildren();
  if (!messages || messages.length === 0) {
    container.textContent = isSnapshot
      ? "No messages in the saved snapshot."
      : "Waiting for data...";
    return;
  }

  messages.slice().reverse().forEach((message) => {
    const row = document.createElement("div");
    row.className = "message";
    const time = document.createElement("time");
    time.textContent = message.timestamp || "";
    const text = document.createElement("span");
    text.textContent = message.text || "";
    row.append(time, text);
    container.appendChild(row);
  });
}

function drawChart(history) {
  const canvas = $("#chart");
  const context = canvas.getContext("2d");
  const width = canvas.width;
  const height = canvas.height;
  context.clearRect(0, 0, width, height);
  context.strokeStyle = "#34445a";

  for (let row = 1; row <= 4; row += 1) {
    const y = (height / 4) * row;
    context.beginPath();
    context.moveTo(0, y);
    context.lineTo(width, y);
    context.stroke();
  }

  if (!history || history.length < 2) return;
  const values = history.map((item) => Number(item.reading));
  const min = Math.min(...values);
  const range = Math.max(...values) - min || 1;
  context.beginPath();
  context.strokeStyle = "#21d4c2";
  context.lineWidth = 3;
  values.forEach((value, index) => {
    const x = (index / (values.length - 1)) * width;
    const y = height - ((value - min) / range) * (height - 16) - 8;
    if (index === 0) context.moveTo(x, y);
    else context.lineTo(x, y);
  });
  context.stroke();
}

function render(data, isSnapshot) {
  $("#connection").textContent = isSnapshot
    ? "GITHUB PAGES · SAVED SNAPSHOT"
    : data.connected
      ? `LIVE DATA (${data.port || "HC-05"})`
      : data.portOpen
        ? `PORT OPEN (${data.port}) — WAITING FOR DATA`
        : `NOT CONNECTED${data.port ? ` (${data.port})` : ""}`;
  $("#connection").className = `status ${!isSnapshot && data.connected ? "online" : ""}`;

  $("#sound").textContent = data.reading === null || data.reading === undefined
    ? isSnapshot ? "NO SAVED READING" : "WAITING..."
    : data.reading;
  $("#updated").textContent = data.lastUpdate
    ? `${isSnapshot ? "Snapshot from" : "Last reading:"} ${data.lastUpdate}`
    : isSnapshot
      ? "No saved reading yet. Add a snapshot file to show sensor data here."
      : "Live sound sensor reading from Arduino";
  $("#ai-status").textContent = data.aiStatus || "No saved AI status";
  $("#anomaly").textContent = data.anomaly
    ? "⚠ AI flagged the reading as unusual."
    : isSnapshot
      ? "No anomaly reported in the saved snapshot."
      : "No anomaly reported";
  $("#connection-detail").textContent = isSnapshot
    ? data.lastUpdate
      ? "Showing the last snapshot saved to GitHub. Start the bridge on your laptop for live readings."
      : "The snapshot file is present, but it contains no readings yet. Live HC-05 data needs the local bridge."
    : data.connected
      ? "The local bridge is receiving Arduino data."
      : data.portOpen
        ? "The serial port is open; waiting for the Arduino to send a line of data."
        : "Start the local Python bridge on the laptop paired with the HC-05.";
  renderMessages(data.messages || [], isSnapshot);
  drawChart(data.history || []);
}

async function renderSnapshot() {
  try {
    render(await getJson("data/latest.json", {cache: "no-store"}), true);
  } catch {
    render({
      reading: null,
      anomaly: false,
      aiStatus: "No saved AI status",
      lastUpdate: null,
      history: [],
      messages: []
    }, true);
  }
}

async function refresh() {
  if (staticMode) {
    await renderSnapshot();
    return;
  }

  try {
    render(await getJson("api/status"), false);
  } catch {
    staticMode = true;
    await renderSnapshot();
  }
}

$("#connect-button").addEventListener("click", () => {
  const help = $("#connection-help");
  const expanded = $("#connect-button").getAttribute("aria-expanded") === "true";
  help.hidden = expanded;
  $("#connect-button").setAttribute("aria-expanded", String(!expanded));
  $("#connect-button").textContent = expanded ? "How to connect" : "Hide connection steps";
});

async function answerFromSnapshot(question) {
  let data;
  try {
    data = await getJson("data/latest.json", {cache: "no-store"});
  } catch {
    data = null;
  }

  if (!data || data.reading === null || data.reading === undefined) {
    return "No saved sensor reading is available yet. GitHub Pages only shows snapshots; run the local bridge for live readings.";
  }
  if (/(unusual|anomal|abnormal)/.test(question)) {
    return data.anomaly
      ? "The latest saved reading was flagged as unusual."
      : "The latest saved reading was not flagged as unusual.";
  }
  if (/(learn|ai|model|baseline)/.test(question)) {
    return `${data.aiStatus || "No AI status was saved."} This is snapshot data, not a live response.`;
  }
  return `The latest saved sound reading is ${data.reading}. Live answers require the local bridge.`;
}

$("#question-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const input = $("#question");
  const question = input.value.trim().toLowerCase();
  if (!question) return;

  const log = $("#chat-log");
  const userMessage = document.createElement("p");
  userMessage.className = "user";
  userMessage.textContent = `You: ${input.value.trim()}`;
  log.appendChild(userMessage);

  const answerMessage = document.createElement("p");
  answerMessage.className = "assistant";
  if (staticMode) {
    answerMessage.textContent = `Guardian: ${await answerFromSnapshot(question)}`;
  } else {
    try {
      const result = await getJson("api/question", {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({question})
      });
      answerMessage.textContent = `Guardian: ${result.answer}`;
    } catch {
      staticMode = true;
      answerMessage.textContent = `Guardian: ${await answerFromSnapshot(question)}`;
    }
  }

  log.appendChild(answerMessage);
  input.value = "";
  log.scrollTop = log.scrollHeight;
});

async function poll() {
  await refresh();
  setTimeout(poll, staticMode ? 15000 : 1000);
}

poll();
