# 🫀 ESP32 ECG Monitor

A simulated ECG monitor built with an **ESP32**, featuring a real-time waveform display on an OLED screen, BPM readout on an LCD, and live BPM publishing over **MQTT via Wi-Fi**.

> 🔗 Simulate this project on [Wokwi](https://wokwi.com/projects/463090008251548673)

---

## 📸 Overview

This project simulates a heartbeat (ECG) signal and:
- Renders a scrolling ECG waveform on a **128×64 OLED** display
- Calculates and shows the **BPM** (beats per minute) in real time
- Mirrors the BPM reading on a **16×2 LCD**
- Publishes BPM data every **5 seconds** to an MQTT broker over Wi-Fi

---

## 🧰 Hardware Components

| Component | Description |
|---|---|
| ESP32 DevKit v1 | Main microcontroller |
| SSD1306 OLED (128×64) | ECG waveform + BPM display (I2C) |
| LCD1602 (16×2) | Status and BPM display (4-bit parallel) |

---

## 🔌 Wiring

### OLED (I2C)

| ESP32 Pin | OLED Pin |
|---|---|
| GPIO 21 | SDA |
| GPIO 22 | SCL |
| 3V3 | VCC |
| GND | GND |

### LCD1602 (4-bit mode)

| ESP32 Pin | LCD Pin |
|---|---|
| GPIO 12 | RS |
| GPIO 11 | E |
| GPIO 5 | D4 |
| GPIO 4 | D5 |
| GPIO 3 | D6 |
| GPIO 2 | D7 |
| 3V3 | VCC |
| GND | GND, RW |

---

## 📡 Wi-Fi & MQTT Configuration

Edit the following constants at the top of `sketch.ino`:

```cpp
const char* WIFI_SSID   = "your-wifi-ssid";
const char* WIFI_PASS   = "your-wifi-password";
const char* MQTT_BROKER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "ecg/bpm";
```

BPM is published to the `ecg/bpm` topic every 5 seconds. You can subscribe to this topic with any MQTT client (e.g. MQTT Explorer, Node-RED, Home Assistant).

---

## 📚 Libraries Required

Install these via the Arduino Library Manager:

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [LiquidCrystal](https://www.arduino.cc/en/Reference/LiquidCrystal) *(built-in)*
- [ArduinoMqttClient](https://github.com/arduino-libraries/ArduinoMqttClient)

---

## 🚀 How It Works

1. On boot, the ESP32 connects to Wi-Fi and then to the MQTT broker — status is shown on the LCD.
2. A pre-defined ECG waveform array is continuously looped to simulate a heartbeat signal.
3. The waveform is drawn as a scrolling line graph on the OLED.
4. BPM is calculated from the time interval between detected peaks in the waveform.
5. Every 5 seconds, the current BPM is published to the MQTT topic.
6. A small circle flashes on the OLED with each detected heartbeat.

---

## 📁 Project Structure

```
├── sketch.ino        # Main Arduino sketch
├── diagram.json      # Wokwi circuit diagram
├── libraries.txt     # Wokwi library list
└── wokwi-project.txt # Wokwi project link
```

---

## 🛠️ Getting Started

1. Clone this repository
2. Open `sketch.ino` in the Arduino IDE
3. Install the required libraries
4. Update Wi-Fi credentials in the sketch
5. Select **ESP32 Dev Module** as your board
6. Upload and open the Serial Monitor

Or simply [simulate it on Wokwi](https://wokwi.com/projects/463090008251548673) — no hardware needed!

---

## 🎓 Academic Context

Developed as part of the **Embedded Systems & IoT** module at **École Polytechnique de Sousse**, 2nd year preparatory cycle (ICT) — academic year **2025–2026**.

---

## 📄 License

This project is for academic purposes only.

## 👤 Author

**Imen Ben Khraief**
