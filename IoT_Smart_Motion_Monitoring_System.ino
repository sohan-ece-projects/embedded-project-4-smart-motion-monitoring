#include <WiFiS3.h>

// WiFi Credentials
char ssid[] = "YOUR_HOTSPOT_NAME";
char pass[] = "YOUR_HOTSPOT_PASSWORD";

// Pin Configuration
const int PIR_PIN = 2;
const int LED_PIN = 9;

// WiFi Server
WiFiServer server(80);

// Reconnection Timer
unsigned long previousReconnect = 0;
const unsigned long reconnectInterval = 5000;

// Sensor Status
int motionState = LOW;
int ledState = LOW;

bool serverStarted = false;

void connectWiFi() {
  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
    Serial.println("Waiting for WiFi connection...");
  }

 Serial.println();
Serial.println("==============================");
Serial.println("WIFI CONNECTED SUCCESSFULLY!");

Serial.print("CURRENT IP ADDRESS: ");
Serial.println(WiFi.localIP());

Serial.println("WEB SERVER STARTED!");
Serial.println("==============================");
Serial.println();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  Serial.println("IoT Smart Motion Monitoring System");

  connectWiFi();
}

void loop() {

  // 1. Read PIR Sensor
  motionState = digitalRead(PIR_PIN);

  if (motionState == HIGH) {
    ledState = HIGH;
    digitalWrite(LED_PIN, HIGH);
   // Serial.println("Motion Detected | LED ON");
  }
  else {
    ledState = LOW;
    digitalWrite(LED_PIN, LOW);
   //Serial.println("No Motion | LED OFF");
  }

  // 2. Check WiFi Connection
  if (WiFi.status() != WL_CONNECTED) {

    if (serverStarted) {
      Serial.println("WIFI DISCONNECTED!");
      serverStarted = false;
    }

    // Automatic reconnection attempt
    if (millis() - previousReconnect >= reconnectInterval) {

      previousReconnect = millis();

      Serial.println("RECONNECTING TO WIFI...");

      WiFi.begin(ssid, pass);
    }
  }

  // 3. Restore Web Server after reconnection
  else if (!serverStarted) {

    Serial.println("WIFI CONNECTED AGAIN!");

    Serial.print("New IP Address: ");
    Serial.println(WiFi.localIP());

    server.begin();
    serverStarted = true;

    Serial.println("Web Server Restarted!");
  }

  // 4. Handle Browser Requests
  if (WiFi.status() == WL_CONNECTED && serverStarted) {

    WiFiClient client = server.available();

    if (client) {

      String request = client.readStringUntil('\r');
      client.readStringUntil('\n');

      // Read remaining HTTP headers
      unsigned long timeout = millis();

      while (client.connected() && millis() - timeout < 1000) {
        if (client.available()) {
          String line = client.readStringUntil('\n');
          if (line == "\r" || line.length() == 0) {
            break;
          }
        }
      }

      // Dashboard Page
      if (request.indexOf("GET /data") >= 0) {

        String json = "{";
        json += "\"motion\":\"";
        json += (motionState == HIGH ? "Motion Detected" : "No Motion");
        json += "\",\"led\":\"";
        json += (ledState == HIGH ? "ON" : "OFF");
        json += "\",\"wifi\":\"CONNECTED";
        json += "\",\"ip\":\"";
        json += WiFi.localIP().toString();
        json += "\"}";

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: application/json");
        client.println("Cache-Control: no-store");
        client.println("Connection: close");
        client.println();
        client.println(json);
      }

      // Main Dashboard
      else {

        client.println("HTTP/1.1 200 OK");
        client.println("Content-Type: text/html");
        client.println("Cache-Control: no-store");
        client.println("Connection: close");
        client.println();

        client.println(R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>IoT Smart Motion Dashboard</title>

<style>
body {
  font-family: Arial;
  background: #eef2f7;
  text-align: center;
  padding: 15px;
}

.container {
  background: white;
  max-width: 450px;
  margin: auto;
  padding: 20px;
  border-radius: 12px;
}

.status {
  padding: 12px;
  margin: 12px;
  border-radius: 8px;
  background: #e8eef5;
}

.value {
  font-size: 20px;
  font-weight: bold;
}

</style>
</head>

<body>

<div class="container">

<h2>IoT Smart Motion Monitoring</h2>
<p>Arduino UNO R4 WiFi</p>

<div class="status">
<h3>Arduino WiFi Status</h3>
<div class="value" id="wifi">WAITING...</div>
</div>

<div class="status">
<h3>Dashboard Data Link</h3>
<div class="value" id="link">WAITING...</div>
</div>

<div class="status">
<h3>Motion Status</h3>
<div class="value" id="motion">WAITING...</div>
</div>

<div class="status">
<h3>LED Status</h3>
<div class="value" id="led">WAITING...</div>
</div>

<div class="status">
<h3>Arduino IP Address</h3>
<div class="value" id="ip">WAITING...</div>
</div>

<p>Automatic Data Refresh: 1.5 Seconds</p>

</div>

<script>

async function updateDashboard() {

  try {

    const response = await fetch('/data?t=' + Date.now(), {
      cache: 'no-store'
    });

    if (!response.ok) {
      throw new Error("Server unavailable");
    }

    const data = await response.json();

    document.getElementById("wifi").innerText =
      data.wifi;

    document.getElementById("link").innerText =
      "CONNECTED";

    document.getElementById("motion").innerText =
      data.motion;

    document.getElementById("led").innerText =
      data.led;

    document.getElementById("ip").innerText =
      data.ip;

  }

  catch(error) {

    document.getElementById("wifi").innerText =
      "NOT REACHABLE";

    document.getElementById("link").innerText =
      "CONNECTION LOST";

    document.getElementById("motion").innerText =
      "NO LIVE DATA";

    document.getElementById("led").innerText =
      "NO LIVE DATA";

    document.getElementById("ip").innerText =
      "WAITING FOR CONNECTION";

  }

}

updateDashboard();

setInterval(updateDashboard, 1500);

</script>

</body>
</html>
)rawliteral");

      }

      delay(1);
      client.stop();
    }
  }

  delay(100);
}