

# 🌐 IoT Weather Station using ESP8266

An **IoT-based Weather Monitoring System** built using **ESP8266 (NodeMCU)** that measures environmental parameters such as **temperature, humidity, atmospheric pressure, and air quality** and displays them on a **web dashboard hosted by the ESP8266**.

The dashboard auto-refreshes every **5 seconds** and includes **dark mode, animated bars, and sensor status indicators**.

---

# 📷 Project Overview

This project collects real-time environmental data from sensors and hosts a **local web server** on the ESP8266.
Users can access the dashboard through a browser using the **device IP address**.

Example:

```
http://192.168.x.x
```

---

# ⚙️ Hardware Components

| Component       | Description                   |
| --------------- | ----------------------------- |
| ESP8266 NodeMCU | WiFi Microcontroller          |
| DHT22           | Temperature & Humidity Sensor |
| BMP280          | Atmospheric Pressure Sensor   |
| MQ2             | Gas / Air Quality Sensor      |
| Breadboard      | Circuit prototyping           |
| Jumper Wires    | Connections                   |

---

# 🔌 Pin Configuration

| Sensor     | ESP8266 Pin |
| ---------- | ----------- |
| DHT22      | D4          |
| BMP280 SDA | D7          |
| BMP280 SCL | D5          |
| MQ2        | A0          |

---

# 📡 Features

✅ Real-time sensor monitoring
✅ Built-in **ESP8266 web server**
✅ Auto-refresh dashboard every **5 seconds**
✅ **Dark mode toggle** 🌙
✅ Sensor health status indicator
✅ Animated progress bars for readings
✅ Responsive UI for mobile devices
✅ WiFi connectivity

---

# 📊 Monitored Parameters

| Parameter                  | Sensor |
| -------------------------- | ------ |
| Temperature (°C)           | DHT22  |
| Humidity (%)               | DHT22  |
| Atmospheric Pressure (hPa) | BMP280 |
| Air Quality (Gas Level)    | MQ2    |

---

# 🧠 How It Works

1. ESP8266 connects to a **WiFi network**
2. Sensors collect environmental data
3. ESP8266 hosts a **web server on port 80**
4. Sensor readings are embedded into an **HTML dashboard**
5. Browser loads the page and refreshes every **5 seconds**

---

# 🖥️ Web Dashboard Features

The web dashboard includes:

* Temperature, humidity, pressure and air quality cards
* Animated sensor value bars
* Sensor status indicators (OK / FAIL)
* Dark mode support
* Mobile-friendly layout

---

# 🚀 Installation & Setup

### 1️⃣ Install Arduino IDE Libraries

Install the following libraries:

* `ESP8266WiFi`
* `Adafruit BMP280`
* `Adafruit Unified Sensor`
* `DHT Sensor Library`

---

### 2️⃣ Upload the Code

Upload the code to your **ESP8266 NodeMCU** using Arduino IDE.

---

### 3️⃣ Connect to WiFi

Update your WiFi credentials in the code:

```cpp
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
```

---

### 4️⃣ Open the Web Dashboard

After uploading, open the **Serial Monitor** and note the IP address:

```
Connected to WiFi
192.168.x.x
```

Open that IP in your browser.

---

# 📁 Project Structure

```
IOT_weather_station
│
├── IOT_weather_station.ino
├── README.md
```

---

# 🔒 Security Note

Do **not upload real WiFi credentials** to public repositories.

Replace them before pushing code.

---

# 📈 Future Improvements

* Cloud IoT integration
* Data logging
* Mobile app integration
* Historical graphs
* Weather prediction using ML
* MQTT / Thingspeak integration

---

# 👨‍💻 Author

**Om Sahu**

IoT | Embedded Systems | Electronics Enthusiast

