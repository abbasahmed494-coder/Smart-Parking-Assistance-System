# Test Results and Verification Plan

> **Status:** Expected results below are derived from the uploaded `src/main.cpp`. They are a verification plan, not a claim that the hardware or simulator has already been run.

## 1. Functional test matrix

| Test | Target / measured distance | Expected LED | Expected buzzer | Expected result from source logic |
|---:|---:|---|---|---|
| 1 | 150 cm | Green | Off | Clear zone |
| 2 | 120 cm | Green | Off | Clear zone |
| 3 | 100 cm | Yellow | Intermittent, 2 kHz | 100 cm is not greater than 100 |
| 4 | 75 cm | Yellow | Intermittent, 2 kHz | Caution zone |
| 5 | 50 cm | Red | Intermittent, 2.5 kHz | 50 cm is not greater than 50 |
| 6 | 35 cm | Red | Intermittent, 2.5 kHz | Close zone |
| 7 | 20 cm | Red | Continuous, 3 kHz | 20 cm is not greater than 20 |
| 8 | 10 cm | Red | Continuous, 3 kHz | Immediate stop zone |
| 9 | No echo / timeout | Green | Off | Source assigns 999 cm; this is a known fail-safe limitation |

## 2. Procedure

1. Check all wiring against [`wiring-diagram.png`](wiring-diagram.png), especially the TRIG/ECHO pins and common ground.
2. Upload the firmware to the Arduino Uno.
3. Open the Serial Monitor at 9600 baud.
4. Place a flat target in front of the HC-SR04 and vary the distance through the test values.
5. Observe the active LED and listen for the buzzer pattern.
6. Record the measured serial distance, actual target distance, and observed outputs in the table below.

## 3. Physical test record (fill in during testing)

| Target distance | Serial reading | LED observed | Buzzer observed | Pass / notes |
|---:|---|---|---|---|
| 150 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 100 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 75 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 50 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 35 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 20 cm | Not yet measured | Not yet tested | Not yet tested | Pending |
| 10 cm | Not yet measured | Not yet tested | Not yet tested | Pending |

## 4. Acceptance criteria

- Serial Monitor prints a distance value in centimetres on each loop.
- The LED matches the four distance bands in the functional test matrix.
- The buzzer is silent above 100 cm, intermittent in the two middle bands, and continuous at 20 cm or less.
- Boundary readings at 100 cm, 50 cm, and 20 cm follow the exact comparisons in the source.

## 5. Known issue to address in a future revision

A zero-duration echo is converted to 999 cm and activates the green LED. Verify this behavior intentionally during development, and consider replacing it with a distinct sensor-error indication before using the design in any real parking situation.
