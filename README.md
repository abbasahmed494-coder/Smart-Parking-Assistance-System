# Smart Parking Assistance System

An Arduino Uno-based parking proximity assistant. An HC-SR04 ultrasonic sensor measures the distance to an obstacle, three LEDs show the current proximity zone, and a buzzer provides audible alerts as the vehicle approaches an obstacle.

> **Portfolio note:** The wiring diagram in this repository is the circuit image supplied for this project. The `dashboard.png`, `system-architecture.png`, and `demo.gif` are illustrative portfolio visuals. The GIF demonstrates the intended threshold behavior with sample distances; it is not a recording of a live hardware test.

## Project overview

The system repeatedly measures the distance in centimetres and selects one of four warning states:

| Measured distance | Indicator | Buzzer behavior |
|---|---|---|
| More than 100 cm | Green LED | Off |
| More than 50 cm and up to 100 cm | Yellow LED | Intermittent 2 kHz tone; toggles every 500 ms |
| More than 20 cm and up to 50 cm | Red LED | Intermittent 2.5 kHz tone; toggles every 150 ms |
| 20 cm or less | Red LED | Continuous 3 kHz tone |

The exact boundary behavior follows the conditions in `src/main.cpp`: 100 cm is yellow, 50 cm is red/intermittent, and 20 cm is red/continuous.

## Hardware

- Arduino Uno
- HC-SR04 ultrasonic distance sensor
- 1 green, 1 yellow, and 1 red LED
- 3 current-limiting resistors (use approximately 220 Ω for typical indicator LEDs)
- Passive piezo buzzer
- Breadboard and jumper wires
- USB cable / suitable 5 V USB supply

## Pin connections

| Module / component | Arduino Uno connection |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Green LED anode (through resistor) | D2 |
| Yellow LED anode (through resistor) | D3 |
| Red LED anode (through resistor) | D4 |
| LED cathodes | GND |
| Buzzer positive (+) | D5 |
| Buzzer negative (−) | GND |

All components must share a common ground. Confirm the polarity of the LEDs and buzzer before powering the circuit. The uploaded diagram is included at [`docs/wiring-diagram.png`](docs/wiring-diagram.png) and [`media/circuit.png`](media/circuit.png).

## System architecture

![System architecture](docs/system-architecture.png)

The ultrasonic sensor supplies an echo pulse to the Uno. The sketch converts the pulse duration into a distance, applies the threshold rules, drives the corresponding LED and buzzer, and prints the measured distance to the Serial Monitor at 9600 baud.

## Circuit and demonstration visuals

![Supplied circuit](media/circuit.png)

![Illustrative dashboard](media/dashboard.png)

![Illustrative distance sequence](media/demo.gif)

## Software setup (PlatformIO)

1. Install Visual Studio Code and the PlatformIO IDE extension.
2. Open this repository folder in VS Code.
3. Connect the Arduino Uno over USB and select the correct serial/COM port in PlatformIO when prompted.
4. Build the firmware with **PlatformIO: Build**.
5. Upload with **PlatformIO: Upload**.
6. Open **PlatformIO: Monitor** and set the monitor speed to **9600 baud**.

The project uses the Arduino framework and built-in Arduino functions only. No additional third-party libraries are required.

### Arduino IDE alternative

Open `src/main.cpp` in a PlatformIO project, or copy its contents into an Arduino sketch file named `SmartParkingAssistanceSystem.ino`. Select **Arduino Uno** and the correct port, then upload. Open Serial Monitor at **9600 baud**.

## Repository structure

```text
Smart-Parking-Assistance-System/
├── README.md
├── libraries.txt
├── platformio.ini
├── .gitignore
├── src/
│   └── main.cpp
├── docs/
│   ├── wiring-diagram.png
│   ├── system-architecture.png
│   ├── system-description.md
│   └── test-results.md
└── media/
    ├── circuit.png
    ├── dashboard.png
    └── demo.gif
```

## Testing and limitations

The expected threshold cases are documented in [`docs/test-results.md`](docs/test-results.md). They are derived from the uploaded sketch and should be verified on the assembled circuit or in a compatible simulator; no physical test results are claimed here.

**Important timeout behavior in the supplied code:** `pulseIn()` is called with a 30,000 µs timeout. When it returns zero, the sketch assigns `distance = 999`, which selects the green / buzzer-off state. This means a disconnected, miswired, or non-responding sensor can appear as a clear path. Do not rely on this prototype as a vehicle safety device. A production design should distinguish a sensor fault/no-echo condition from a valid clear-distance measurement and use an appropriate fail-safe warning.

This is a learning/portfolio prototype. It is a single-sensor proximity indicator; it does not identify parking-space markings, detect slot occupancy, control vehicle braking, or replace driver observation.

## Author

**Ahmed Abbas**  
Mechatronics Engineering | Embedded Systems | Automotive Engineering  
GitHub: [abbasahmed494-coder](https://github.com/abbasahmed494-coder)  
LinkedIn: [Ahmed Abbas](https://www.linkedin.com/in/ahmed-abbas-7a7b04221/)
