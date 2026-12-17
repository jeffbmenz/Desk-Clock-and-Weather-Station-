ESP32 Desk Clock and Weather Station

Project Overview

An ESP32-based desk clock and weather monitoring system that displays time, room temperature, humidity, and online weather information through an OLED display.

The system uses Wi-Fi connectivity to synchronise time through an NTP server and retrieve weather information from the Open-Meteo API.

Features

Digital Clock: Displays synchronised time and date.

Room Monitoring: Measures room temperature and humidity using a DHT11 sensor.

Weather Updates: Retrieves current weather information through the Open-Meteo API.

OLED Display: Presents information using an SSD1306 OLED screen.

Display Navigation: Switches between three display modes using a push button.

Hardware Components

Component

Purpose

ESP32

Main microcontroller

DHT11

Temperature and humidity sensor

SSD1306 OLED

Display interface

Push Button

Display mode selection

Breadboard and Jumper Wires

Circuit assembly

Software and Libraries

Arduino IDE

C++

Adafruit SSD1306

DHT Sensor Library

ArduinoJson

ESP32 Wi-Fi and HTTPClient libraries

Project Images

Physical Prototype



Clock Mode



Room Monitoring



Weather Display



How It Works

The ESP32 connects to a Wi-Fi network.

Time and date are synchronised using an NTP server.

The DHT11 measures room temperature and humidity.

Weather information is retrieved from the Open-Meteo API.

The OLED displays the information in three selectable modes.

Author

jeffbmenz
