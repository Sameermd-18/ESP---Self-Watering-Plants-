# 🌱 ESP32 Smart Self-Watering & Plant Monitoring System

An IoT-based smart plant watering system built using **ESP32**, which automatically waters plants based on soil moisture, temperature, and humidity. The system also supports **manual control and real-time monitoring via the Blynk IoT platform**.

This project demonstrates embedded systems fundamentals, sensor integration, relay control, and cloud-based monitoring.

---

## 🚀 Features

- 🌡️ Real-time **temperature & humidity monitoring** (DHT11)
- 🌱 **Soil moisture–based automatic irrigation**
- 🚰 **Water level safety check** to protect pump
- 📱 **Manual pump control via Blynk app**
- ⏱️ Dynamic pump ON time based on environmental conditions
- ☁️ Live data visualization on Blynk dashboard
- 🔒 Automatic/manual mode prioritization

---

## 🧠 How It Works

1. ESP32 reads:
   - Soil moisture
   - Temperature
   - Humidity
   - Water level
2. Sensor data is sent to **Blynk Cloud** every 2 seconds.
3. If soil moisture drops below a threshold:
   - Pump turns ON automatically
   - Pump duration adjusts based on temperature & humidity
4. If water level is too low:
   - Pump is forcefully turned OFF (safety)
5. User can **override automation manually** from the Blynk app.

---

## 🔧 Hardware Components

- ESP32 Development Board
- DHT11 Temperature & Humidity Sensor
- Capacitive Soil Moisture Sensor
- Relay Module
- Water Pump
- Water Level Sensor (optional)
- Power Supply
- Connecting wires

---

## 💻 Software & Libraries

- Arduino IDE
- ESP32 Board Package
- Blynk IoT Platform
- Libraries used:
  - `WiFi.h`
  - `BlynkSimpleEsp32.h`
  - `DHT.h`

---

## 📲 Blynk Virtual Pins Mapping

| Parameter        | Virtual Pin |
|------------------|-------------|
| Humidity         | V0          |
| Manual Pump      | V1          |
| Soil Moisture    | V2          |
| Temperature      | V3          |
| Water Level      | V4          |

---

## ⚙️ Pin Configuration

| Component          | ESP32 Pin |
|--------------------|-----------|
| DHT11 Data         | GPIO 14   |
| Soil Sensor        | GPIO 34   |
| Relay Module       | GPIO 26   |
| Water Level Sensor | GPIO 35   |

---

## ▶️ How to Run the Project

1. Clone this repository
2. Open the code in **Arduino IDE**
3. Install required libraries
4. Update:
   - WiFi credentials
   - Blynk Auth Token
5. Upload the code to ESP32
6. Open Serial Monitor (115200 baud)
7. Monitor and control your plant via the **Blynk mobile app**

---

## 🔮 Future Improvements

- Add OLED display for local monitoring
- Convert soil threshold to adjustable slider in Blynk
- Add notification alerts (low water level / dry soil)
- Integrate weather-based irrigation logic
- Power optimization using deep sleep
- Mobile app UI improvements

---

## 👨‍💻 Author

Built with ❤️ by an ECE student exploring **Embedded Systems, IoT, and Automation**.

