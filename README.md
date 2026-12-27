<div align="center">

# Smart Irrigation

**Automated garden watering on an Arduino Uno, driven by real-time soil moisture, temperature, and humidity readings.**

Built by **Daksh Jain**, **Mahit Marri**, **Yash Kathrani**, and **Dhruv Gupta**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2B%2B-Arduino%20IDE-00599C?logo=cplusplus&logoColor=white)
![Sensor](https://img.shields.io/badge/Sensor-DHT11-2E8B57)
![Sensor](https://img.shields.io/badge/Sensor-Soil%20Moisture-8B5A2B)
![Tests](https://img.shields.io/badge/unit%20tests-4127%20checks%20passing-brightgreen)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)
[![Devpost](https://img.shields.io/badge/Devpost-Smart%20Irrigation-003E54?logo=devpost&logoColor=white)](https://devpost.com/software/smart-irrigation-u3jm96)

[Overview](#overview) · [How it works](#how-it-works) · [Architecture](#system--hardware-architecture) · [Pinout](#hardware-components--pinout) · [Control logic](#control-logic) · [Quickstart](#quickstart) · [Layout](#repository-layout) · [Team](#team)

</div>

---

## Overview

Home gardens and small farms waste water when irrigation runs on a fixed schedule instead of on what the soil actually needs. **Smart Irrigation** is a low-cost controller built from readily available sensors and an Arduino Uno. It continuously monitors soil moisture, temperature, and humidity, decides whether the soil is **Dry**, **Moist**, or **Wet**, and drives a water pump through a motor-driver channel. Status is printed to the serial monitor, and a two-colour LED shows the current state.

The project is documented on [Devpost](https://devpost.com/software/smart-irrigation-u3jm96), and a demo recording is included in [`media/demo.mp4`](media/demo.mp4).

## Highlights

* **Sensor-driven control.** A soil moisture sensor on `A0` is sampled every loop, and the reading is classified against two thresholds: **400** and **950** (raw 10-bit ADC values).
* **Environmental monitoring.** A DHT11 on `D2` supplies temperature (read in both °C and °F) and humidity, which are printed to the serial monitor at 9600 baud.
* **Motor-driver pump output.** Pump 1 is switched through direction inputs `IN1`/`IN2` with its enable line `ENA` held HIGH.
* **Modular, testable firmware.** Pin assignments live in `config.h`, and the moisture classification and pump/LED decision live in hardware-independent `irrigation_logic.{h,cpp}`.
* **Host-side unit tests.** The decision logic compiles with plain `g++` and is covered by **4127 checks** across the full 0–1023 ADC range.

## How it works

1. **Sense.** Read the soil moisture sensor, plus DHT11 humidity and temperature.
2. **Classify.** Map the raw soil reading to Dry (`> 950`), Moist (`400`–`950`), or Wet (`< 400`).
3. **Decide.** `irrigation::decide()` returns the pump command, LED colour, and serial status label for that band.
4. **Actuate.** Drive pump 1 and the status LED, then print the label.
5. **Report.** After 500 ms, print temperature (°F) and humidity (%), then wait 2000 ms before the next cycle.

## System & hardware architecture

```mermaid
flowchart LR
    SM["Soil moisture sensor<br/>(A0)"] --> UNO
    DHT["DHT11 temperature<br/>& humidity (D2)"] --> UNO
    subgraph UNO["Arduino Uno"]
        READ["Read sensors"] --> LOGIC["irrigation::decide()<br/>Dry / Moist / Wet"]
    end
    LOGIC -->|"IN1 = 13, IN2 = 12, ENA = 9"| DRV["Pump 1 motor-driver channel"]
    DRV --> PUMP["Water pump"]
    LOGIC -->|"red = A2, green = A3"| LED["Two-colour status LED"]
    LOGIC -->|"9600 baud"| SER["Serial monitor"]
    LCD["I2C 16x2 LCD (0x27)<br/>declared, not driven in current firmware"] -.-> UNO
```

## Hardware components & pinout

Components listed on the Devpost page and in the original README: Arduino Uno, DHT11 temperature/humidity sensor, soil moisture sensor, I2C LCD, water pumps, relay/motor-driver module, and connecting wires. Devpost also tags 3D printing, Autodesk Fusion 360, Blynk, and a button.

| Signal | Arduino pin | Direction | Role in firmware |
| --- | --- | --- | --- |
| DHT11 data | `D2` | Input | Temperature and humidity readings |
| Soil moisture | `A0` | Analog input | Raw moisture reading (0–1023) |
| Pump 1 `IN1` | `D13` | Output | HIGH when pump 1 is on |
| Pump 1 `IN2` | `D12` | Output | LOW when pump 1 is on or off |
| Pump 1 `ENA` | `D9` | Output | Set HIGH once in `setup()` |
| Pump 2 `IN3` | `D4` | Output | Configured as output; pump 2 is not commanded in `loop()` |
| Pump 2 `IN4` | `D3` | Output | Configured as output; pump 2 is not commanded in `loop()` |
| Pump 2 `ENB` | `D11` | Output | Configured as output; never written |
| LED red | `A2` | PWM output | `analogWrite` red channel |
| LED green | `A3` | PWM output | `analogWrite` green channel |
| LCD | I2C (`0x27`) | — | `LiquidCrystal_I2C lcd(0x27, 16, 2)` is constructed but not initialised or written |

## Control logic

| Raw soil reading | Band | Serial label | Pump 1 | LED |
| --- | --- | --- | --- | --- |
| `> 950` | Dry | `Dry > Motor ON` | ON | Red (255, 0) |
| `400`–`950` | Moist | `Moist > Motor ON` | ON | Red (255, 0) |
| `< 400` | Wet | `Wet > Motor ON` | ON | Red (255, 0) |

Pump 1 is turned on by setting `IN1` HIGH and `IN2` LOW, and off by setting both LOW. `pump1Off()` is defined but not called by the current loop.

> **Note on the current behaviour.** In the firmware as committed, every soil band commands pump 1 on. Earlier revisions in this repository's history switched pump 1 off for the Moist and Wet bands (`Moist > Motor OFF`, `Wet > Motor OFF`, LED green). The refactor keeps the latest committed behaviour unchanged; restoring threshold-based shutoff is a natural next step, along with the fail-safe behaviour described on Devpost (making sure the pumps cannot run continuously if a sensor malfunctions).

## Quickstart

### 1. Wire the board

Connect the components using the [pinout table](#hardware-components--pinout).

### 2. Flash the firmware

Install the **DHT sensor library** (and its dependency **Adafruit Unified Sensor**) and **LiquidCrystal I2C** from the Arduino IDE Library Manager.

In the Arduino IDE, open `firmware/Smart_Irrigation/Smart_Irrigation.ino`, select **Arduino Uno**, and upload. Open the Serial Monitor at **9600 baud**.

With `arduino-cli`:

```bash
arduino-cli core install arduino:avr
arduino-cli lib install "DHT sensor library" "Adafruit Unified Sensor" "LiquidCrystal I2C"
arduino-cli compile --fqbn arduino:avr:uno firmware/Smart_Irrigation
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno firmware/Smart_Irrigation
```

### 3. Run the unit tests

The tests build on any machine with `g++` and `make`; no Arduino toolchain is required.

```bash
make -C tests test
```

```text
4127 checks, 0 failures
All irrigation logic tests passed.
```

## Repository layout

```text
Smart-Irrigation/
├── firmware/
│   └── Smart_Irrigation/
│       ├── Smart_Irrigation.ino   # setup(), loop(), pump and LED output helpers
│       ├── config.h               # pin assignments, LCD settings, baud rate, delays
│       ├── irrigation_logic.h     # soil bands, thresholds, Decision type
│       └── irrigation_logic.cpp   # classification and pump/LED decision
├── tests/
│   ├── Makefile                   # make -C tests test
│   └── test_irrigation_logic.cpp  # host-side unit tests
├── media/
│   └── demo.mp4                   # project demo video
├── LICENSE
└── README.md
```

## Roadmap

Ideas listed on the Devpost page under "What's next":

* App integration for remote monitoring and control.
* User-configurable thresholds and irrigation schedules.
* Additional sensors, such as light sensors.
* Predicting irrigation needs from weather forecasts and plant growth.

## Team

| Member | Contribution (from Devpost) |
| --- | --- |
| **Daksh Jain** | Developed the code and logic for sensor integration; video editing |
| **Mahit Marri** | Designed and built the circuit, and coded the microcontroller |
| **Yash Kathrani** | Team member |
| **Dhruv Gupta** | Team member |

Project page: [devpost.com/software/smart-irrigation-u3jm96](https://devpost.com/software/smart-irrigation-u3jm96)

## Demo

The project demo video is in [`media/demo.mp4`](media/demo.mp4) (about 27 seconds).

## License

Released under the [MIT License](LICENSE). Copyright (c) 2026 Daksh Jain.

## Contact

Daksh Jain · [dakshj2020@gmail.com](mailto:dakshj2020@gmail.com)
