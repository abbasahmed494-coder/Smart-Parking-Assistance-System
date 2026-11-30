# System Description

## 1. Purpose

The Smart Parking Assistance System is a small embedded prototype that provides visual and audible feedback as an obstacle gets closer to an ultrasonic sensor. It is intended as a learning project for Arduino GPIO, pulse measurement, distance calculation, threshold-based control, and buzzer signaling.

## 2. Main components

- **Arduino Uno:** Reads the ultrasonic echo pulse and controls the LEDs and buzzer.
- **HC-SR04:** Emits an ultrasonic burst and returns an echo pulse whose duration is used to estimate distance.
- **Green LED:** Indicates the far/clear band.
- **Yellow LED:** Indicates the caution band.
- **Red LED:** Indicates the close/stop band.
- **Piezo buzzer:** Provides increasingly urgent audible feedback.

## 3. I/O assignment

| Signal | Pin | Direction |
|---|---:|---|
| HC-SR04 TRIG | D9 | Output |
| HC-SR04 ECHO | D10 | Input |
| Green LED | D2 | Output |
| Yellow LED | D3 | Output |
| Red LED | D4 | Output |
| Buzzer | D5 | Output |

Power the HC-SR04 from the Uno 5 V and GND pins. Connect the ground sides of the LEDs and buzzer to the common ground. Each LED requires its own current-limiting resistor.

## 4. Software operation

1. Initialize serial communication at 9600 baud and configure the sensor, LEDs, and buzzer pins.
2. Pull TRIG low briefly, send a 10 µs trigger pulse, and measure the ECHO high pulse with `pulseIn()`.
3. Convert the echo duration to centimetres using `duration * 0.0343 / 2.0`.
4. Print the calculated distance to the Serial Monitor.
5. Turn all three LEDs off, then select the output state using the distance thresholds.
6. Repeat after a 50 ms delay.

## 5. Distance and alert logic

| Condition in source | Active LED | Buzzer |
|---|---|---|
| `distance > 100` | Green (D2) | Off |
| `distance > 50` after the previous condition | Yellow (D3) | 2 kHz tone toggled every 500 ms |
| `distance > 20` after the previous conditions | Red (D4) | 2.5 kHz tone toggled every 150 ms |
| Otherwise (`distance <= 20`) | Red (D4) | Continuous 3 kHz tone |

The range boundaries are inclusive on the lower side of each band: 100 cm is yellow, 50 cm is red with an intermittent tone, and 20 cm is red with a continuous tone.

## 6. No-echo behavior and limitations

The sketch sets the distance to 999 cm when `pulseIn()` returns zero (30 ms timeout). The 999 cm value enters the green state. This is the behavior of the supplied source, not a robust sensor-fault strategy. A sensor fault or missing echo can therefore be interpreted as a clear path. For safer future revisions, add an explicit invalid-measurement/fault state, filter noisy readings, and validate the sensor range before allowing the green indication.

The measured value is an estimate and can vary with target angle, surface, environmental conditions, and sensor limitations. The project provides proximity feedback only; it is not an automotive-grade safety system.

## 7. Suggested verification

Move a flat target in front of the sensor at known distances, compare the Serial Monitor reading with a ruler/tape measurement, and verify the LED and buzzer response at each threshold. See [`test-results.md`](test-results.md) for the expected cases. Record actual measurements separately when testing the physical circuit.
