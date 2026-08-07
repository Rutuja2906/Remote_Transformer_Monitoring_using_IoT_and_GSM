# Transformer Parameter Monitoring using NodeMCU ESP8266

This repository contains the embedded programs developed for a bachelor thesis project involving transformer parameter monitoring with a NodeMCU ESP8266.

The project interfaces multiple sensors with the NodeMCU and sends measured values to ThingSpeak over Wi-Fi.

## Programs

### 1. Voltage, IR, Humidity and Temperature Monitoring

File: `voltage_ir_humidity_temperature.ino`

The program interfaces the following measurements/sensors:

- Voltage measurement using EmonLib
- IR sensor input
- DHT11 humidity sensor
- DHT11 temperature measurement
- DS18B20 temperature sensor
- ESP8266 Wi-Fi communication
- ThingSpeak cloud data upload

ThingSpeak fields used in the original program:

| ThingSpeak Field | Parameter |
| --- | --- |
| Field 1 | Voltage |
| Field 2 | Humidity |
| Field 3 | IR sensor output |
| Field 4 | Temperature |

### 2. Current Sensor Program

File: `current_sensor.ino`

This file contains the current-sensor program exactly as recorded in the bachelor thesis report. The source code in the report is identical to the first program, and it has therefore been preserved without changing the program logic.

## Hardware and Sensors

- NodeMCU ESP8266
- DHT11 temperature and humidity sensor
- DS18B20 temperature sensor
- IR sensor
- Voltage sensing circuit
- Wi-Fi connection for ThingSpeak communication

## Arduino Libraries

The programs use the following libraries:

- `ESP8266WiFi`
- `ESP8266HTTPClient`
- `OneWire`
- `DallasTemperature`
- `EmonLib`
- `DHT`

Install the required libraries through the Arduino IDE Library Manager or the appropriate library source before compiling the project.

## Pin Configuration

The original code uses:

| Function | Pin |
| --- | --- |
| IR sensor input | GPIO16 |
| Analog voltage input | A0 |
| DS18B20 / OneWire bus | GPIO2 |
| DHT11 | D6 |

## Cloud Communication

The program connects the ESP8266 to Wi-Fi and uploads sensor readings to ThingSpeak using HTTP requests.

> **Note:** The Wi-Fi credentials and ThingSpeak Write API key shown in the source files are retained from the original bachelor thesis code. For a public GitHub repository, these values should normally be replaced with placeholders or moved to a separate configuration file before publishing.

## Repository Structure

```text
transformer-parameter-monitoring/
├── README.md
├── voltage_ir_humidity_temperature.ino
└── current_sensor.ino
```

## Original Project Context

The objective of the project was to monitor transformer-related parameters using sensor interfaces connected to a NodeMCU and transmit the measurements to a cloud platform for remote monitoring.

The code in this repository has been reconstructed from the original bachelor thesis report. The program logic has not been modified.
