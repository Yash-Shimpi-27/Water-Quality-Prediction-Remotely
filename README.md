# IoT-Based Water Quality Monitoring System

An ESP32-based IoT project for monitoring key water quality parameters using multiple sensors and transmitting readings to the ThingSpeak cloud platform for remote monitoring.

The system is designed to collect water temperature, pH, Total Dissolved Solids (TDS), and turbidity data.

**Academic Project:** Third-Year B.E. Electronics and Telecommunication Engineering

---

## Project Overview

The ESP32 acts as the central controller and interfaces with three analog sensor modules and a digital temperature sensor. It reads the sensor outputs, processes the readings using firmware calculation functions, and sends the available values to ThingSpeak over Wi-Fi.

This repository contains a **reconstructed firmware implementation based on the original project design**. The original hardware and firmware are no longer available, so the pin assignments and calibration constants in the current code are proposed/example values and have not been physically verified.

## System Architecture

```mermaid
flowchart TD
    subgraph S["Water Quality Sensors"]
        A["pH Sensor Module"]
        B["TDS Sensor Module"]
        C["Turbidity Sensor Module"]
        D["DS18B20 Temperature Sensor"]
    end

    subgraph E["ESP32 DevKit V1"]
        M["Sensor Data Acquisition"]
        P["Reading Processing and Calculations"]
        O["Serial Monitor Output"]
        M --> P
        P --> O
    end

    A -->|"Analog Output"| M
    B -->|"Analog Output"| M
    C -->|"Analog Output"| M
    D -->|"OneWire / Digital"| M

    P -->|"Wi-Fi / HTTP"| W["ThingSpeak Cloud"]
    W --> V["Remote Data Monitoring"]
```

## Hardware Components

| Component | Function |
|---|---|
| ESP32 DevKit V1 | Main controller and Wi-Fi connectivity |
| pH Sensor Module | Measures the pH level of water |
| TDS Sensor Module | Estimates total dissolved solids |
| Turbidity Sensor Module | Estimates water turbidity |
| DS18B20 | Measures water temperature |
| Jumper Wires | Hardware connections |

## Pin Connections

The following GPIO assignments are used in the reconstructed firmware. They are proposed assignments and may differ from the original circuit.

| Sensor / Module | Interface | ESP32 Pin |
|---|---|---|
| Turbidity Sensor | Analog Output | GPIO 34 |
| TDS Sensor | Analog Output | GPIO 35 |
| pH Sensor | Analog Output | GPIO 32 |
| DS18B20 | OneWire Data | GPIO 4 |

**Hardware note:** Connect the sensor grounds and ESP32 ground together. The DS18B20 data line generally requires a 4.7 kΩ pull-up resistor to its supply voltage. Verify each analog module's output voltage before connecting it to the ESP32; the ADC input must remain within the board's permitted voltage range.

## Communication and Data Flow

- **Analog ADC:** Reads the pH, TDS, and turbidity sensor module outputs.
- **OneWire:** Communicates with the DS18B20 temperature sensor.
- **Wi-Fi:** Connects the ESP32 to the wireless network.
- **HTTP:** Sends the processed readings to ThingSpeak.

## Working Principle

1. The ESP32 initializes the sensor interfaces and Wi-Fi connection.
2. The analog outputs of the pH, TDS, and turbidity modules are sampled through the ESP32 ADC.
3. The DS18B20 provides the water temperature over the OneWire interface.
4. The firmware processes the sensor readings using separate calculation functions.
5. The readings and connection status are displayed on the Serial Monitor.
6. The ESP32 sends the available readings to ThingSpeak using an HTTP request.
7. ThingSpeak stores the incoming values for remote monitoring.

## Implemented Firmware Functions

- Analog sensor sampling and voltage conversion.
- Water temperature acquisition using DS18B20.
- pH calculation using example calibration voltages.
- TDS estimation with temperature compensation.
- Turbidity estimation using example conversion coefficients.
- Wi-Fi connection and reconnection handling.
- Periodic HTTP data upload to ThingSpeak.
- Serial Monitor output for readings and status.

## ThingSpeak Field Configuration

| ThingSpeak Field | Parameter | Unit |
|---|---|---|
| Field 1 | Temperature | °C |
| Field 2 | pH | pH |
| Field 3 | TDS | ppm |
| Field 4 | Turbidity | NTU |

The firmware is configured for a 20-second upload interval.

## Software and Technologies

- Embedded C/C++
- ESP32 DevKit V1
- Arduino IDE
- OneWire
- DallasTemperature
- ESP32 Wi-Fi
- HTTPClient
- ThingSpeak IoT Cloud Platform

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

## Setup and Execution

1. Install Arduino IDE and configure the ESP32 board package.
2. Install the **OneWire** and **DallasTemperature** libraries.
3. Open `water_quality_monitoring.ino` in Arduino IDE.
4. Select the ESP32 DevKit V1 board and the correct COM port.
5. Enter your Wi-Fi network name and password in the firmware.
6. Enter your ThingSpeak Write API Key.
7. Configure a ThingSpeak channel with the four fields listed above.
8. Verify the proposed pin connections and analog voltage compatibility before connecting hardware.
9. Upload the firmware to the ESP32.
10. Open the Serial Monitor at **115200 baud** to view readings and connection/upload status.

**Credential safety:** Do not commit real Wi-Fi passwords or ThingSpeak API keys to a public repository. Replace them with placeholders before publishing.

## Current Limitations

- This repository contains reconstructed firmware because the original firmware and hardware are no longer available.
- The GPIO assignments are proposed and have not been checked against the original circuit.
- The pH calibration voltages are examples and must be replaced with values obtained through calibration using standard buffer solutions.
- The TDS conversion and temperature-compensation formula require validation with the actual sensor module and calibration solution.
- The turbidity conversion coefficients are examples and are module-specific; they require calibration.
- ESP32 ADC measurements and sensor outputs may require voltage conditioning and calibration for reliable readings.
- The firmware has not been compiled and validated on the original physical hardware.
- The displayed engineering units should therefore be treated as estimates until the complete sensor system is calibrated and tested.

## Future Improvements

- Validate the reconstructed firmware on an ESP32 and the actual sensor modules.
- Calibrate pH, TDS, and turbidity sensors using suitable reference solutions.
- Improve ADC filtering and measurement stability.
- Add configurable water quality thresholds and alert notifications.
- Add historical plots and a dedicated monitoring dashboard.
- Document verified circuit photographs, wiring, and test results when hardware becomes available.

---

**Project Type:** Embedded Systems and IoT

**Project Status:** Reconstructed firmware implementation — pending physical hardware validation and sensor calibration.
