# Smart Irrigation

Arduino Uno irrigation controller built by Daksh Jain, Mahit Marri, Yash Kathrani and Dhruv Gupta. It reads a soil moisture sensor and a DHT11 temperature/humidity sensor, classifies the soil as **Dry**, **Moist** or **Wet** (thresholds 400 and 950 on the raw 10-bit ADC reading), and drives a water pump through a motor-driver channel, with a two-colour status LED and serial output at 9600 baud.

The moisture classification and pump/LED decision live in hardware-independent `irrigation_logic.{h,cpp}`, covered by **4,127 host-side checks** across the full 0–1023 ADC range (`make -C tests test`).

**Current status:** in the firmware as committed, every soil band commands pump 1 on, so the pump does not yet switch off when the soil is Moist or Wet. See [Limitations and current status](#limitations-and-current-status).

Project page: [Devpost](https://devpost.com/software/smart-irrigation-u3jm96) · Demo video: [`media/demo.mp4`](media/demo.mp4) (about 27 seconds)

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

See [Limitations and current status](#limitations-and-current-status) for how the pump behaves in the current firmware.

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

## Limitations and current status

* **Pump stays on in every band.** In the firmware as committed, every soil band commands pump 1 on. Earlier revisions in this repository's history switched pump 1 off for the Moist and Wet bands (`Moist > Motor OFF`, `Wet > Motor OFF`, LED green). The refactor keeps the latest committed behaviour unchanged; restoring threshold-based shutoff is a natural next step, along with the fail-safe behaviour described on Devpost (making sure the pumps cannot run continuously if a sensor malfunctions).
* **Host-side testing only.** The 4,127 checks run the decision logic compiled with plain `g++` on a host machine across the full 0–1023 ADC range. They do not exercise real sensor ADC readings, the DHT11, the motor driver or the pump on hardware.
* **Pump 2 and the LCD are not driven.** Pump 2's driver pins (`D4`, `D3`, `D11`) are configured as outputs but never commanded in `loop()`, and the I2C 16x2 LCD is constructed but never initialised or written.
* **Not yet built:** the Devpost roadmap items (app integration, user-configurable thresholds and schedules, extra sensors, weather-based prediction).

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

## License

Released under the [Apache License 2.0](LICENSE). Copyright (c) 2026 Daksh Jain.

## Contact

Daksh Jain · [dakshj2020@gmail.com](mailto:dakshj2020@gmail.com)
