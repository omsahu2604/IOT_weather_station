#include <ESP8266WiFi.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <DHT.h>

// WiFi credentials
const char* ssid = "Abhijeet";
const char* password = "omsairam";

// Sensor configuration
#define DHTPIN D4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

#define SDA_PIN 2  // D7
#define SCL_PIN 14 // D5
Adafruit_BMP280 bmp;

#define MQ2PIN A0

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(SDA_PIN, SCL_PIN);
  dht.begin();
  if (!bmp.begin(0x76)) {
    Serial.println("Could not find BMP280!");
    while (1);
  }

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("Client Connected");
    String currentLine = "";

    while (client.connected()) {
      if (client.available()) {
        char c = client.read();
        if (c == '\n' && currentLine.length() == 0) {
          float temp = dht.readTemperature();
          float hum = dht.readHumidity();
          float pres = bmp.readPressure() / 100.0F;
          int air = analogRead(MQ2PIN);

          String html = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";
          html += R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta http-equiv="refresh" content="5">
  <title>IoT Weather Station</title>
  <style>
    :root {
      --bg-color: #f4f6f8;
      --text-color: #333;
      --box-bg: #fff;
      --primary: #004aad;
      --bar-bg: #ddd;
      --footer: #999;
    }
    body.dark {
      --bg-color: #121212;
      --text-color: #eee;
      --box-bg: #1f1f1f;
      --bar-bg: #333;
      --footer: #aaa;
    }
    body {
      font-family: 'Segoe UI', sans-serif;
      background: var(--bg-color);
      color: var(--text-color);
      padding: 20px;
      margin: 0;
    }
    h1 {
      text-align: center;
      background: var(--primary);
      color: #fff;
      padding: 15px;
      margin-bottom: 30px;
      box-shadow: 0 2px 5px rgba(0,0,0,0.2);
      position: relative;
    }
    .toggle {
      position: absolute;
      right: 20px;
      top: 15px;
      cursor: pointer;
    }
    .grid {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
      gap: 20px;
      max-width: 1000px;
      margin: 0 auto;
    }
    .box {
      background: var(--box-bg);
      border-radius: 15px;
      box-shadow: 0 4px 10px rgba(0,0,0,0.1);
      padding: 20px;
      text-align: center;
    }
    .box h2 { font-size: 1.2rem; margin-bottom: 10px; }
    .reading { font-size: 2rem; color: var(--primary); margin: 10px 0; }
    .label { font-size: 0.95rem; color: #666; }
    .bar-container {
      height: 18px;
      background: var(--bar-bg);
      border-radius: 10px;
      overflow: hidden;
      margin-top: 10px;
    }
    .bar {
      height: 100%;
      background: var(--primary);
      width: 0%;
      transition: width 1s ease-in-out;
    }
    .status { margin-top: 10px; font-size: 0.85rem; font-weight: bold; }
    .ok { color: green; }
    .fail { color: red; }
    footer {
      text-align: center;
      margin-top: 40px;
      color: var(--footer);
      font-size: 0.9rem;
    }
  </style>
</head>
<body>
  <h1>🌐 Ralio Technologies - IoT Weather Station
    <label class="toggle">
      🌙 <input type="checkbox" id="darkMode" onchange="toggleDark()" />
    </label>
  </h1>
  <div class="grid">
    <div class="box">
      <h2>🌡️ Temperature</h2>
      <div class="reading" id="temp">)rawliteral" + String(temp) + R"rawliteral( °C</div>
      <div class="label">DHT22 Sensor</div>
      <div class="status" id="tempStatus">Status: --</div>
      <div class="bar-container"><div class="bar" id="tempBar"></div></div>
    </div>
    <div class="box">
      <h2>💧 Humidity</h2>
      <div class="reading" id="hum">)rawliteral" + String(hum) + R"rawliteral( %</div>
      <div class="label">DHT22 Sensor</div>
      <div class="status" id="humStatus">Status: --</div>
      <div class="bar-container"><div class="bar" id="humBar"></div></div>
    </div>
    <div class="box">
      <h2>⛰️ Pressure</h2>
      <div class="reading" id="pres">)rawliteral" + String(pres) + R"rawliteral( hPa</div>
      <div class="label">BMP280 Sensor</div>
      <div class="status" id="presStatus">Status: --</div>
      <div class="bar-container"><div class="bar" id="presBar"></div></div>
    </div>
    <div class="box">
      <h2>🌫️ Air Quality</h2>
      <div class="reading" id="air">)rawliteral" + String(air) + R"rawliteral(</div>
      <div class="label">MQ2 Sensor (Raw)</div>
      <div class="status" id="airStatus">Status: --</div>
      <div class="bar-container"><div class="bar" id="airBar"></div></div>
    </div>
  </div>
  <footer>
    <p>Developed by Ralio Technologies ✨ | Auto-refresh every 5s</p>
  </footer>
  <script>
    let temp = )rawliteral" + String(temp) + R"rawliteral(;
    let hum = )rawliteral" + String(hum) + R"rawliteral(;
    let pres = )rawliteral" + String(pres) + R"rawliteral(;
    let air = )rawliteral" + String(air) + R"rawliteral(;

    document.getElementById('tempBar').style.width = (temp / 50 * 100) + "%";
    document.getElementById('humBar').style.width = (hum / 100 * 100) + "%";
    document.getElementById('presBar').style.width = ((pres - 900) / 200 * 100) + "%";
    document.getElementById('airBar').style.width = (air / 1024 * 100) + "%";

    function checkStatus(v, min, max, id) {
      let el = document.getElementById(id);
      el.innerHTML = v >= min && v <= max
        ? "Status: <span class='ok'>OK</span>"
        : "Status: <span class='fail'>FAIL</span>";
    }

    checkStatus(temp, -40, 80, 'tempStatus');
    checkStatus(hum, 0, 100, 'humStatus');
    checkStatus(pres, 800, 1100, 'presStatus');
    checkStatus(air, 100, 900, 'airStatus');

    function toggleDark() {
      document.body.classList.toggle('dark');
      localStorage.setItem("dark", document.body.classList.contains("dark"));
    }

    document.getElementById('darkMode').checked = localStorage.getItem("dark") === "true";
    if (localStorage.getItem("dark") === "true") {
      document.body.classList.add("dark");
    }
  </script>
</body>
</html>
)rawliteral";

          client.print(html);
          break;
        }

        if (c != '\r') currentLine += c;
        else currentLine = "";
      }
    }

    delay(1);
    client.stop();
    Serial.println("Client Disconnected");
  }
}
