# ESP32 Captive Portal – Basketball Goal Counter

An ESP32-S3 based Basketball Goal Counter using an HC-SR04 Ultrasonic Sensor and a Wi-Fi Captive Portal.

## Project Overview

This project detects basketball movement using an ultrasonic sensor and automatically counts detected basketball passages.

The ESP32 hosts a Wi-Fi Access Point and provides a web-based dashboard to display the total goal count.

## Features

- Wi-Fi Access Point
- Captive Portal
- HC-SR04 Ultrasonic Sensor
- Automatic Basketball Detection
- Automatic Goal Counting
- Live Goal Count Display
- Web-based Reset Button

## Hardware Requirements

- ESP32-S3 N16R8
- HC-SR04 Ultrasonic Sensor
- 1kΩ Resistor
- 2kΩ Resistor
- Jumper Wires

## Software Requirements

- Arduino IDE
- ESP32 Board Package
- WiFi Library
- WebServer Library
- DNSServer Library

## Pin Configuration

| Component | ESP32 Pin |
|---|---|
| Sensor TRIG | GPIO 5 |
| Sensor ECHO | GPIO 18 (Voltage Divider) |
| Sensor VCC | 5V / VIN |
| Sensor GND | GND |

## Working Principle

1. The ultrasonic sensor measures the distance.
2. When an object is detected within 7 cm, the ESP32 records the detection.
3. When the object leaves the detection area, the goal counter increases by one.
4. The web dashboard displays the updated count.
5. Users can reset the counter through the web interface.

## Wi-Fi Configuration

| Setting | Value |
|---|---|
| Wi-Fi Name | Basketball-Counter |
| Password | 12345678 |
| IP Address | 192.168.4.1 |

## Version History

- Version 1.0 – Initial ESP32 LED Captive Portal.
- Version 2.0 – Basketball Goal Counter with Ultrasonic Sensor.

## Technologies Used

- C++
- Arduino IDE
- ESP32
- HTML
- CSS
- JavaScript
- Wi-Fi
- Ultrasonic Sensor

## Author

Akila Viraj
