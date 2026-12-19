// app.js  —  the BEHAVIOUR of the page. This replaces client.cpp + json_parser.cpp.
//
// 1. Connect to the C++ Boost.Beast server over WebSocket
// 2. When a button is clicked, send a file name (like client.cpp did)
// 3. When a reply arrives, read the JSON and show it in the right card
//    (the same "T" check your C++ ParseJson() did: "t" = trade, "q" = quote)

// ===== Block A: Settings =====
const SERVER_URL = "ws://127.0.0.1:8080";   // same address and port as before


// ===== Block B: Find the parts of the page we will change =====
const statusLabel = document.getElementById("status");
const tradeButton = document.getElementById("tradeButton");
const quoteButton = document.getElementById("quoteButton");
const errorBox    = document.getElementById("errorBox");

// Small helper: put text into the page element with this id
function setText(id, value) {
  document.getElementById(id).textContent = value;
}


// ===== Block C: Connect to the server =====
// This one line does what io_context + resolver + connect + handshake did in C++.
const socket = new WebSocket(SERVER_URL);

socket.onopen = function () {                // handshake finished
  statusLabel.textContent = "Connected";
  statusLabel.className = "status connected";
  tradeButton.disabled = false;              // now the buttons can be used
  quoteButton.disabled = false;
};

socket.onclose = function () {               // server stopped or connection lost
  statusLabel.textContent = "Disconnected";
  statusLabel.className = "status disconnected";
  tradeButton.disabled = true;
  quoteButton.disabled = true;
};

socket.onerror = function () {               // could not connect at all
  showError("Could not connect to " + SERVER_URL + ". Is the server running?");
};


// ===== Block D: Buttons send a file name (like ws.write in client.cpp) =====
tradeButton.onclick = function () {
  socket.send("example_trade.json");
};

quoteButton.onclick = function () {
  socket.send("example_quote.json");
};


// ===== Block E: A reply arrives (like ws.read + ParseJson in client.cpp) =====
socket.onmessage = function (event) {
  let data;
  try {
    data = JSON.parse(event.data);           // text -> JavaScript object
  } catch (e) {
    showError("Received something that is not valid JSON.");
    return;
  }

  if (data.error) {                          // the server sent {"error": "..."}
    showError("Server error: " + data.error);
    return;
  }

  hideError();
  if (data.T === "t") {
    showTrade(data);
  } else if (data.T === "q") {
    showQuote(data);
  } else {
    showError("Unknown message type: " + data.T);
  }
};


// ===== Block F: Put the values on the screen =====
// Same fields as your C++ ParseTrade(): T, i, S, x, p, s, t, z, c
function showTrade(data) {
  setText("trade-symbol",     data.S);
  setText("trade-price",      data.p);
  setText("trade-size",       data.s);
  setText("trade-exchange",   data.x);
  setText("trade-id",         data.i);
  setText("trade-time",       data.t);
  setText("trade-tape",       data.z);
  setText("trade-conditions", data.c.join(", "));
}

// Same fields as your C++ ParseQuote(): bp/bs/bx, ap/as/ax, t, z, c
function showQuote(data) {
  setText("quote-symbol",     data.S);
  setText("quote-bid",        data.bp + " x " + data.bs + " (exchange " + data.bx + ")");
  setText("quote-ask",        data.ap + " x " + data.as + " (exchange " + data.ax + ")");
  setText("quote-spread",     (data.ap - data.bp).toFixed(2));
  setText("quote-time",       data.t);
  setText("quote-tape",       data.z);
  setText("quote-conditions", data.c.join(", "));
}


// ===== Block G: Show or hide the error message =====
function showError(message) {
  errorBox.textContent = message;
  errorBox.hidden = false;
}

function hideError() {
  errorBox.hidden = true;
}
