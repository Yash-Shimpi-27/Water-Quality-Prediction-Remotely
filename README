# IoT-Based Water Quality Monitoring System

## Project Overview

The IoT-Based Water Quality Monitoring System is designed to monitor important water quality parameters using an ESP32 microcontroller and multiple sensors.

The system collects temperature, pH, Total Dissolved Solids (TDS), and turbidity readings. The ESP32 processes the sensor data and transmits the readings to the ThingSpeak cloud platform through Wi-Fi for remote monitoring.

This repository contains a reconstructed firmware implementation based on the original project design.

## Features

- Monitoring of water temperature using the DS18B20 sensor.
- pH measurement using an analog pH sensor module.
- TDS measurement using an analog TDS sensor module.
- Turbidity measurement using an analog turbidity sensor module.
- ESP32-based sensor data acquisition and processing.
- Wireless data transmission through Wi-Fi.
- Cloud-based monitoring using ThingSpeak.
- Periodic sensor readings and cloud updates.

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 DevKit V1 | Main controller |
| DS18B20 | Water temperature measurement |
| pH Sensor Module | pH measurement |
| TDS Sensor Module | Total Dissolved Solids measurement |
| Turbidity Sensor Module | Water turbidity measurement |
| Jumper Wires | Hardware connections |

## System Architecture

```text
       Water Quality Sensors
                |
      ---------------------
      |        |          |
     pH       TDS     Turbidity
      |        |          |
      ---------------------
                |
             ESP32
                |
          DS18B20 Sensor
                |
             Wi-Fi
                |
          ThingSpeak Cloud
                |
       Remote Data Monitoring
```

## Proposed Pin Connections

The following GPIO assignments are used in the reconstructed firmware for the ESP32 DevKit V1.

| Sensor | ESP32 GPIO |
|---|---|
| Turbidity Analog Output | GPIO 34 |
| TDS Analog Output | GPIO 35 |
| pH Analog Output | GPIO 32 |
| DS18B20 Data | GPIO 4 |

**Note:** These are proposed pin assignments and may differ from the original hardware connections.

For the DS18B20, a 4.7 kΩ pull-up resistor is generally required between the data line and its supply voltage.

Ensure that analog sensor outputs remain within the ESP32 ADC input voltage limits. Use suitable voltage conditioning where necessary.

## Software and Technologies

- Embedded C/C++
- Arduino IDE
- ESP32
- OneWire Library
- DallasTemperature Library
- Wi-Fi Library
- HTTPClient Library
- ThingSpeak IoT Cloud Platform

## Working Principle

1. The sensors collect water quality parameters.
2. The ESP32 reads the analog outputs from the pH, TDS, and turbidity modules.
3. The DS18B20 sensor provides the water temperature.
4. The ESP32 processes the sensor readings using the corresponding calculation functions.
5. The processed readings are displayed through the Serial Monitor.
6. The ESP32 connects to Wi-Fi and sends available readings to ThingSpeak.
7. ThingSpeak stores the received values for remote monitoring.

## ThingSpeak Field Configuration

| ThingSpeak Field | Parameter | Unit |
|---|---|---|
| Field 1 | Temperature | °C |
| Field 2 | pH | pH |
| Field 3 | TDS | ppm |
| Field 4 | Turbidity | NTU |

The firmware is configured to send updates at a 20-second interval.

## Repository Structure

```text
Water-Quality-Prediction-Remotely/
│
├── firmware/
│   └── water_quality_monitoring/
│       └── water_quality_monitoring.ino
│
└── README.md
```

## Setup and Configuration

1. Install Arduino IDE and the ESP32 board package.
2. Install the OneWire and DallasTemperature libraries.
3. Open `water_quality_monitoring.ino`.
4. Select the appropriate ESP32 DevKit V1 board and COM port.
5. Enter your Wi-Fi credentials in the firmware.
6. Enter your ThingSpeak Write API Key.
7. Configure the ThingSpeak channel with the four fields listed above.
8. Upload the firmware to the ESP32.
9. Open the Serial Monitor at 115200 baud to observe sensor readings and communication status.

## Important Limitations

- This repository contains a reconstructed implementation because the original firmware and hardware are no longer available.
- The GPIO assignments are proposed and have not been verified against the original circuit.
- The pH calibration voltages are example values and require calibration using standard buffer solutions.
- The TDS conversion formula and temperature compensation require validation with the actual sensor module and calibration solutions.
- The turbidity conversion coefficients are examples and require module-specific calibration.
- The firmware has not been physically tested or validated with the original hardware.
- Accurate water quality measurements cannot be guaranteed without hardware testing and calibration.

## Future Improvements

- Physical testing and calibration of all sensors.
- Improved sensor accuracy and noise filtering.
- Addition of water quality threshold alerts.
- Development of a dedicated web or mobile monitoring dashboard.
- Improved data visualization and historical analysis.

## Project Status

**Reconstructed firmware implementation – pending physical hardware validation and sensor calibration.**
