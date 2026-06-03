# ESP32 TM1637 Local Weather Display

This project is a beginner-friendly embedded systems build using an ESP32 microcontroller and a TM1637 4-digit display to show live local weather data.

It is based on the excellent Random Nerd Tutorials guide:  
https://randomnerdtutorials.com/esp32-temperature-tm1637-display/

---

## 🌦️ Overview

This project fetches live weather data from the **WeatherAPI** and displays key information (such as temperature) on a TM1637 7-segment display.

Weather data is retrieved via API from:  
https://www.weatherapi.com/

It was built as a learning exercise to understand:
- Embedded C++ development
- ESP32 programming
- API requests over Wi-Fi
- Display control using TM1637 modules
- Project structure using PlatformIO

---

## ⚙️ Features

- Connects ESP32 to Wi-Fi
- Fetches live weather data from WeatherAPI
- Parses JSON response using ArduinoJson
- Displays temperature on TM1637 4-digit display
- Simple, modular codebase using PlatformIO

---

## 🧰 Hardware Requirements

As per the original tutorial:

- ESP32 DevKit board (any standard ESP32 board should work)
- TM1637 4-digit display module
- Jumper wires
- USB cable for programming the ESP32

---

## 💻 Software & Tools

- PlatformIO (VS Code extension)
- Arduino framework for ESP32
- ArduinoJson library
- TM1637Display library

This project uses **PlatformIO in VS Code** instead of the Arduino IDE for better project structure, dependency management, and build control.

---

## 🔌 Wiring

| TM1637 Pin | ESP32 Pin |
|------------|----------|
| VCC        | 3.3V or 5V |
| GND        | GND |
| CLK        | GPIO 18 (or configurable) |
| DIO        | GPIO 19 (or configurable) |

---

## 🔐 Configuration (Secrets)

Do not commit your personal credentials to GitHub.

Create a `secrets.h` file in the `include/` directory, similar to secrets.example.h, adding your own credentials where shown.
