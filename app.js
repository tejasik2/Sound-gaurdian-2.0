const $ = (selector) => document.querySelector(selector);

async function getJson(url, options) {
  const response = await fetch(url, options);
  if (!response.ok) throw new Error(`Request failed: ${response.status}`);
  return response.json();
}

function renderMessages(messages) {
  const container = $("#messages");
  container.replaceChildren();
  if (!messages || messages.length === 0) {
    container.textContent = "Waiting for data...";
    return;
  }

  messages.slice().reverse().forEach((message) => {
    const row = document.createElement("div");
    row.className = "message";
    const time = document.createElement("time");
    time.textContent = message.timestamp || "";
    const text = document.createElement("span");
    text.textContent = message.text;
    row.append(time, text);
    container.appendChild(row);
  });
}

function drawChart(history) {
  const canvas = $("#chart");
  const ctx = canvas.getContext("2d");
  const width = canvas.width;
  const height = canvas.height;
  ctx.clearRect(0, 0, width, height);
  ctx.strokeStyle = "#34445a";
  ctx.lineWidth = 1;

  for (let row = 1; row <= 4; row += 1) {
    const y = (height / 4) * row;
    ctx.beginPath();
    ctx.moveTo(0, y);
    ctx.lineTo(width, y);
    ctx.stroke();
  }

  if (!history || history.length < 2) return;
  const values = history.map((item) => Number(item.reading));
  const min = Math.min(...values);
  const max = Math.max(...values);
  const range = max - min || 1;
  ctx.beginPath();
  ctx.strokeStyle = "#21d4c2";
  ctx.lineWidth = 3;
  values.forEach((value, index) => {
    const x = (index / (values.length - 1)) * width;
    const y = height - ((value - min) / range) * (height - 16) - 8;
    if (index === 0) ctx.moveTo(x, y);
    else ctx.lineTo(x, y);
  });
  ctx.stroke();
}

function render(data, isSnapshot) {
  const connection = $("#connection");
  connection.textContent = isSnapshot
    ? "SAVED SNAPSHOT"
    : data.connected
      ? `LIVE DATA (${data.port || "HC-05"})`
      : data.portOpen
        ? `PORT OPEN (${data.port}) — WAITING FOR DATA`
        : `NOT CONNECTED${data.port ? ` (${data.port})` : ""}`;
  connection.className = `status ${!isSnapshot && data.connected ? "online" : "offline"}`;

  $("#sound").textContent = data.reading === null || data.reading === undefined
    ? "WAITING..."
    : data.reading;
  $("#updated").textContent = data.lastUpdate
    ? `Last reading: ${data.lastUpdate}`
    : "Live sound sensor reading from Arduino";
  $("#ai-status").textContent = data.aiStatus || "Waiting for sound data";
  $("#anomaly").textContent = data.anomaly
    ? "⚠ AI flagged the latest reading as unusual."
    : "No anomaly reported";
  renderMessages(data.messages || []);
  drawChart(data.history || []);
}

async function refresh() {
  try {
    render(await getJson("/api/status"), false);
  } catch {
    try {
      render(await getJson("data/latest.json"), true);
    } catch {
      $("#connection").textContent = "BRIDGE NOT RUNNING";
      $("#connection").className = "status offline";
    }
  }
}

$("#connect-button").addEventListener("click", () => {
  alert(
    "HC-05 uses Bluetooth Classic serial, which browser Web Bluetooth does not support. " +
    "Pair it in Windows, then run sound_guardian.py on your laptop. " +
    "The browser dashboard connects to that local bridge."
  );
});

$("#question-form").addEventListener("submit", async (event) => {
  event.preventDefault();
  const input = $("#question");
  const question = input.value.trim();
  if (!question) return;

  const log = $("#chat-log");
  const userMessage = document.createElement("p");
  userMessage.className = "user";
  userMessage.textContent = `You: ${question}`;
  log.appendChild(userMessage);
  input.value = "";

  const answerMessage = document.createElement("p");
  answerMessage.className = "assistant";
  try {
    const result = await getJson("/api/question", {
      method: "POST",
      headers: {"Content-Type": "application/json"},
      body: JSON.stringify({question})
    });
    answerMessage.textContent = `Guardian: ${result.answer}`;
  } catch {
    answerMessage.textContent =
      "Guardian: Questions need the local Python bridge running on your laptop.";
  }
  log.appendChild(answerMessage);
  log.scrollTop = log.scrollHeight;
});

refresh();
setInterval(refresh, 1000);
