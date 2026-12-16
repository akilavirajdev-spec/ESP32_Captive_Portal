# 🏀 ESP32 Dual-Sensor Basketball Scoreboard

## 📌 Project Overview

The ESP32 Dual-Sensor Basketball Scoreboard is a wireless basketball scoring system developed using two ESP32-S3 development boards and two HC-SR04 ultrasonic sensors.

The system automatically detects basketball goal events using ultrasonic sensors and updates the scores on a mobile-friendly web dashboard.

A mobile phone can connect directly to the Master ESP32 through Wi-Fi to monitor and control the scoreboard.

## ✨ Main Features

- **Automatic Goal Detection** – Detects goal events using two ultrasonic sensors.
- **Dual ESP32 Communication** – Two ESP32-S3 boards communicate wirelessly.
- **Live Scoreboard** – Displays Team A and Team B scores on a web dashboard.
- **Manual Score Control** – Judges can manually increase or decrease scores using `+` and `−` buttons.
- **Switch Sides** – Changes the team assignments of both physical sensors without resetting scores.
- **Reset Match** – Resets both team scores to zero.
- **Connection Status** – Displays whether the Secondary ESP32 is online or offline.
- **Mobile-Friendly Interface** – Dashboard can be accessed using a smartphone browser.

## 🧰 Hardware Requirements

| No. | Component | Quantity |
|---|---|---:|
| 1 | ESP32-S3 N16R8 Development Board | 2 |
| 2 | HC-SR04 Ultrasonic Sensor | 2 |
| 3 | 1kΩ Resistor | 2 |
| 4 | 2kΩ Resistor | 2 |
| 5 | Jumper Wires | As required |
| 6 | USB Data Cables | 2 |
| 7 | Smartphone | 1 |

## 🔌 Hardware Connections

Both ESP32-S3 boards use the same sensor wiring.

### HC-SR04 to ESP32-S3

| HC-SR04 Pin | ESP32-S3 Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 through a voltage divider |

### ECHO Voltage Divider

The HC-SR04 ECHO output is approximately 5V. The ESP32 GPIO input must be protected from this voltage.

Use a 1kΩ and 2kΩ resistor as follows:

```text
HC-SR04 ECHO
     |
    1kΩ
     |
     +---------- ESP32 GPIO 18
     |
    2kΩ
     |
    GND
```

**Important:** Do not connect the HC-SR04 ECHO pin directly to the ESP32 GPIO pin.

## 📡 System Architecture

The project uses two ESP32-S3 boards.

### 1. Master ESP32

The Master ESP32 is the main controller.

Responsibilities:

- Creates a Wi-Fi Access Point.
- Hosts the web dashboard.
- Reads data from its own ultrasonic sensor.
- Receives goal events from the Secondary ESP32.
- Updates Team A and Team B scores.
- Handles manual score adjustments and side switching.

### 2. Secondary ESP32

The Secondary ESP32 works as a wireless sensor node.

Responsibilities:

- Connects to the Master ESP32 Wi-Fi network.
- Reads its own ultrasonic sensor.
- Detects goal events.
- Sends goal notifications to the Master ESP32.
- Sends periodic heartbeat messages to report its connection status.

### Communication Diagram

```text
              SMARTPHONE
                  |
                  | Wi-Fi
                  |
           MASTER ESP32
           192.168.4.1
                  |
          -----------------
          |               |
     Sensor 1         Wi-Fi Communication
     HC-SR04                |
                       SECONDARY ESP32
                       192.168.4.2
                            |
                         Sensor 2
                         HC-SR04
```

## 📶 Wi-Fi Configuration

The Master ESP32 creates the following Wi-Fi network:

| Setting | Value |
|---|---|
| Wi-Fi Name (SSID) | Basketball-Counter |
| Password | 12345678 |
| Master IP Address | 192.168.4.1 |
| Secondary IP Address | DHCP assigned |
| Web Server Port | 80 |

The Secondary ESP32 connects to the Master ESP32 using the same Wi-Fi credentials.

## 📱 How to Access the Scoreboard

1. Upload the Master code to ESP32 Board 1.
2. Upload the Secondary code to ESP32 Board 2.
3. Power on both ESP32 boards.
4. Connect your smartphone to `Basketball-Counter`.
5. Enter the password `12345678`.
6. Open a web browser.
7. Visit:

```text
http://192.168.4.1/
```

The basketball scoreboard dashboard will appear.

## 🏀 Scoreboard Controls

| Control | Function |
|---|---|
| Team A `+` | Increase Team A score |
| Team A `−` | Decrease Team A score |
| Team B `+` | Increase Team B score |
| Team B `−` | Decrease Team B score |
| SWITCH SIDES | Exchange sensor-to-team assignments |
| RESET MATCH | Reset both team scores |

### Sensor Assignment

**Normal Mode:**

- ESP32 #1 Sensor → Team A
- ESP32 #2 Sensor → Team B

**After Switching Sides:**

- ESP32 #1 Sensor → Team B
- ESP32 #2 Sensor → Team A

Switching sides does not reset the existing scores.

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package for Arduino IDE
- ESP32 Wi-Fi Library
- WebServer Library
- DNSServer Library
- HTTPClient Library

The required libraries are included with the ESP32 Arduino core.

## 📁 Project Structure

```text
Basketball_Scoreboard/
│
├── Basketball_Master/
│   └── Basketball_Master.ino
│
├── Basketball_Second/
│   └── Basketball_Second.ino
│
└── README.md
```

## ⚙️ Sensor Configuration

Both boards use the following initial sensor settings:

| Setting | Value |
|---|---|
| Trigger Pin | GPIO 5 |
| Echo Pin | GPIO 18 |
| Detection Distance | 7 cm |
| Clear Readings | 3 |

The detection distance may need adjustment depending on the physical sensor position and basketball goal setup.

## ⚠️ Current Prototype Limitations

- Scores are stored in RAM and reset when the Master ESP32 restarts.
- Sensor positioning and detection distance must be tested in the actual basketball setup.
- Wireless communication depends on the Master ESP32 being powered on and available.
- This is a prototype and requires further testing before use in official matches.

## 🚀 Future Improvements

- Save match scores in persistent memory.
- Add match timer and game period controls.
- Add a match history system.
- Improve sensor detection reliability.
- Add an advanced referee control panel.
- Add match statistics and score history.

## 👨‍💻 Project Information

**Project Name:** ESP32 Dual-Sensor Basketball Scoreboard

**Platform:** ESP32-S3 N16R8

**Programming Language:** C++ (Arduino Framework)

**Interface:** HTML, CSS and JavaScript

**Communication:** Wi-Fi

**Sensors:** HC-SR04 Ultrasonic Sensors

---

*Developed as an ESP32-based wireless basketball scoring system.*
