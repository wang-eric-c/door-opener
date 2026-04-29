#include "wifi_ap.h"
#include "config.h"
#include "shared.h"

#include <WiFi.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

#define CMD_OPEN 1

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Door</title>
</head>
<body>
  <h2>Door Controller</h2>
  <p id="status">Status: checking...</p>
  <br>
  <input type="password" id="code" placeholder="Enter code">
  <button onclick="submitCode()">Open</button>
  <p id="message"></p>
  <script>
    function pollStatus() {
      fetch('/status')
        .then(r => r.text())
        .then(t => document.getElementById('status').textContent = 'Status: ' + t)
        .catch(() => {});
    }
    pollStatus();
    setInterval(pollStatus, 3000);

    function showMessage(text) {
      const msg = document.getElementById('message');
      msg.textContent = text;
      setTimeout(() => msg.textContent = '', 3000);
    }

    function submitCode() {
      const code = document.getElementById('code').value;
      const data = new FormData();
      data.append('code', code);
      fetch('/open', { method: 'POST', body: data })
        .then(r => r.text())
        .then(t => {
          showMessage(t === 'OK' ? 'Door opening!' : 'Wrong code.');
          document.getElementById('code').value = '';
        })
        .catch(() => showMessage('Error.'));
    }

    document.getElementById('code').addEventListener('keydown', e => {
      if (e.key === 'Enter') submitCode();
    });
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
    server.send(200, "text/html", INDEX_HTML);
}

void handleOpen() {
    String password = server.arg("code");
    if(password == DAILY_CODE) {
        int cmd = CMD_OPEN;
        xQueueSend(servoQueue, &cmd, 0);
        server.send(200, "text/plain", "OK");
    }
    else {
        server.send(200, "text/plain", "WRONG CODE");
    }
}

void handleStatus() {
    if(getDoorStatus()) {
        server.send(200, "text/plain", "OPEN");
    }
    else {
        server.send(200, "text/plain", "CLOSED");
    }
}

void handleCaptivePortal() {
    server.sendHeader("Location", "http://192.168.4.1");
    server.send(302, "text/plain", "");
}

void networkTask(void *pvParameters) {
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
    server.on("/open",   HTTP_POST, handleOpen);
    server.on("/status", HTTP_GET,  handleStatus);
    server.on("/", HTTP_GET, handleRoot);
    server.onNotFound(handleCaptivePortal);
    server.begin();

    while (true) {
        server.handleClient();
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

void dnsTask(void *pvParameters) {
    dnsServer.start(53, "*", IPAddress(192, 168, 4, 1));
    while (true) {
        dnsServer.processNextRequest();
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}
