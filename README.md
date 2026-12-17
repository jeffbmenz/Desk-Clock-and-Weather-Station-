
# ESP32 Desk Clock and Weather Station

## Project Overview

An ESP32-based desk clock and weather monitoring system that displays time, room temperature, humidity, and online weather information through an OLED display.

The system uses Wi-Fi connectivity to synchronise time through an NTP server and retrieve weather information from the Open-Meteo API.

## Features

- **Digital Clock:** Displays synchronised time and date.
- **Room Monitoring:** Measures room temperature and humidity using a DHT11 sensor.
- **Weather Updates:** Retrieves current weather information through the Open-Meteo API.
- **OLED Display:** Presents information using an SSD1306 OLED screen.
- **Display Navigation:** Switches between three display modes using a push button.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| DHT11 | Temperature and humidity sensor |
| SSD1306 OLED | Display interface |
| Push Button | Display mode selection |
| Breadboard and Jumper Wires | Circuit assembly |

## Software and Libraries

- Arduino IDE
- C++
- Adafruit SSD1306
- DHT Sensor Library
- ArduinoJson
- ESP32 Wi-Fi and HTTPClient libraries

## Pin Connections

The following table describes the hardware connections between the ESP32 and its peripherals.

| Component | Pin | ESP32 GPIO |
|---|---|---|
| DHT11 | DATA | GPIO 4 |
| DHT11 | VCC | 3.3V |
| DHT11 | GND | GND |
| OLED SSD1306 | SDA | GPIO 21 |
| OLED SSD1306 | SCL | GPIO 22 |
| OLED SSD1306 | VCC | 3.3V |
| OLED SSD1306 | GND | GND |
| Push Button | Terminal 1 | GPIO 13 |
| Push Button | Terminal 2 | GND |

**Note:** The push button uses the ESP32 internal pull-up resistor through `INPUT_PULLUP`. The OLED uses the ESP32 I2C interface.

## How It Works

1. The ESP32 connects to a Wi-Fi network.
2. Time and date are synchronised using an NTP server.
3. The DHT11 measures room temperature and humidity.
4. Weather information is retrieved from the Open-Meteo API.
5. The OLED displays information in three selectable modes.


