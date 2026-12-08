<div align="center">

# 🌡️ Arduino Temperature IoT

**A simple temperature monitoring system built with Arduino Uno, an analog temperature sensor and a 16×2 LCD display.**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00878F?style=flat-square&logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Sensor](https://img.shields.io/badge/Sensor-LM35-FF8C00?style=flat-square)
![Display](https://img.shields.io/badge/Display-LCD_16x2-2563EB?style=flat-square)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-10B981?style=flat-square)
![Project](https://img.shields.io/badge/Project-Academic-52525B?style=flat-square)

<img src="assets/arduino-temperature-prototype.jpg" width="600" alt="Original working Arduino Uno temperature measurement prototype with a breadboard and LCD display">

*Academic assignment 3 — Temperature sensor and 16×2 LCD display.*

**Authors:** Jakub Kołkowski and Oliver Wójcik

[**Live Wokwi simulation**](https://wokwi.com/projects/418995515919479809) · [**Architecture**](#architecture) · [**Source code**](#source-code) · [**Conclusions**](#conclusions)

</div>

## 📖 Project overview

This academic project focuses on the development of a simple system for visualizing temperature using a temperature sensor, an Arduino Uno microcontroller and a 16×2 LCD display.

The system reads an analog temperature measurement, converts it to degrees Celsius and displays the result on the LCD. The original source code also sends temperature readings to the serial monitor for debugging.

> **Project scope:** This repository documents the original academic assignment and its Wokwi simulation. Although the repository name contains “IoT”, the original report does not describe Wi-Fi, MQTT, cloud services or network communication. These are not claimed as implemented features.

## ✨ Key capabilities

| Area | Implemented approach |
| --- | --- |
| Temperature measurement | Analog sensor connected to Arduino input A0 |
| Temperature conversion | ADC reading converted to millivolts and then degrees Celsius using the LM35 formula |
| Visualization | 16×2 LCD driven by the LiquidCrystal library |
| Serial monitoring | Temperature output through the serial port at 9600 baud |
| Periodic updates | A one-second delay between measurement cycles |
| Simulation | Wokwi project linked below |

## 🛠️ Technology stack and hardware resources

| Component | Purpose |
| --- | --- |
| Arduino Uno | Microcontroller board |
| LCD 16×2 | Displays the measured temperature |
| Temperature sensor | Listed as BC457 in the report's resource list; identified as LM35 in its code and conclusions |
| Jumper wires | Electrical connections |
| Breadboard | Assembly of the prototype |
| Resistors | Circuit components |
| Arduino C++ | Firmware programming |
| LiquidCrystal | LCD control library |
| Wokwi | Online project simulation |

> **Sensor identification note:** The report lists “bc457” among the hardware resources, but its conclusions and source code explicitly refer to the LM35. The code below preserves the LM35 conversion formula from the original report. The exact physical sensor model cannot be confirmed from the report alone.

<a id="architecture"></a>

## 🏗️ Architecture

```mermaid
flowchart LR
    A[Analog temperature sensor] -->|Analog input A0| B[Arduino Uno]
    B --> C[ADC to millivolts]
    C --> D[Temperature in Celsius]
    D --> E[LCD 16x2]
    D --> F[Serial monitor 9600 baud]
```

The diagram represents the measurement and display process described by the original source code.

### Pin assignments from the source code

| Component signal | Arduino Uno pin |
| --- | --- |
| Temperature sensor analog output | A0 |
| LCD RS | D12 |
| LCD E | D11 |
| LCD D4 | D5 |
| LCD D5 | D4 |
| LCD D6 | D3 |
| LCD D7 | D2 |

These are the signal assignments specified in the sketch. The original report does not provide a complete electrical wiring diagram, resistor values or power-pin assignments.

## 🧪 Wokwi simulation

The project also has an online simulation available in Wokwi.

<div align="center">

[![Open in Wokwi](https://img.shields.io/badge/▶_Open_simulation-Wokwi-10B981?style=for-the-badge)](https://wokwi.com/projects/418995515919479809)

</div>

Open the [Wokwi project](https://wokwi.com/projects/418995515919479809) and use the simulator's start control to run the circuit. The expected behavior, based on the academic report, is temperature visualization on the LCD with serial output for debugging.

<a id="source-code"></a>

## 💻 Source code

The following sketch is transcribed from the source-code screenshot on page 3 of the original report. Its logic and pin configuration are preserved. The editable Arduino sketch is available in [`firmware/TemperatureMonitor/TemperatureMonitor.ino`](firmware/TemperatureMonitor/TemperatureMonitor.ino).

```cpp
#include <LiquidCrystal.h>

// LCD initialization: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Analog input for the LM35 temperature sensor
const int tempSensorPin = A0;

void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);
  lcd.setCursor(0, 0);
}

void loop() {
  float temperature = readTemperature();

  Serial.print("Current Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  lcd.setCursor(6, 0);
  lcd.print(temperature);
  lcd.print(" C ");

  delay(1000);
}

float readTemperature() {
  int sensorValue = analogRead(tempSensorPin);
  float voltage = (sensorValue / 1024.0) * 5000;
  float temperature = voltage / 10;

  return temperature;
}
```

### Temperature calculation

The original sketch assumes a 5 V analog reference, a 1024-step ADC conversion and an LM35 output of 10 mV per degree Celsius.

```text
Voltage (mV) = (ADC reading / 1024.0) × 5000
Temperature (°C) = Voltage (mV) / 10
```

### Original source-code screenshot

<div align="center">

<img src="assets/original-sketch.png" width="700" alt="Original Arduino source-code screenshot from the academic report">

</div>

## ✅ Project results

According to the original academic report, the project was successfully completed and enabled temperature visualization using the sensor and LCD display. The authors reported that the assembled circuit and software operated as intended.

The original working prototype is shown at the top of this README. The report describes the measurement as accurate, but it does not include calibration data, quantified measurement error or formal accuracy tests.

## 🧩 Repository structure

```text
.
├── README.md
├── firmware/
│   └── TemperatureMonitor/
│       └── TemperatureMonitor.ino
└── assets/
    ├── arduino-temperature-prototype.jpg
    └── original-sketch.png
```

Open `firmware/TemperatureMonitor/TemperatureMonitor.ino` in Arduino IDE, select Arduino Uno and the appropriate serial port, then upload the sketch to the assembled circuit. The original report specifies signal pin assignments but does not document full wiring.

Both images originate from the academic report. The Wokwi simulation is hosted externally and is linked in this README.

<a id="conclusions"></a>

## 📝 Conclusions

- The system was successfully implemented and visualized temperature measurements using the temperature sensor and LCD.
- The LM35 sensor and 16×2 LCD allow temperature monitoring in real time, with potential applications in environmental monitoring systems.
- The project provided practical experience with Arduino microcontrollers, hardware connections and LCD programming.
- The original code is simple and could be extended with more advanced temperature-reading methods or data storage.
- Measurement performance could be improved by reducing signal interference or using a more precise sensor, depending on application requirements.

## 💡 Skills demonstrated

- Arduino microcontroller programming.
- Assembling hardware connections on a breadboard.
- Reading analog temperature measurements.
- Programming and controlling a 16×2 LCD display.
- Using serial communication for temperature monitoring and debugging.

## 🗺️ Potential improvements

The following improvements were suggested in the original report and are not implemented features:

- Introduce more advanced temperature-reading methods.
- Store measurement data in memory.
- Reduce interference affecting sensor readings.
- Consider more precise temperature sensors for applications with higher accuracy requirements.

---

<div align="center">

**Academic project — Arduino Uno, temperature sensing and LCD visualization.**

Jakub Kołkowski · Oliver Wójcik

</div>
