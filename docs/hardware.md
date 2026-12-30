# Hardware and connections

## Assembly

![Bench assembly](../media/assembly.jpg)

## Components

| HC-SR04 — ultrasonic transducer module | SG90 — microservo and output horn |
| :---: | :---: |
| ![HC-SR04 pin labels](../media/hc-sr04.jpg) | ![SG90 servo](../media/sg90.jpg) |

## Arduino Uno pin connections

![Arduino pin headers](../media/arduino-wiring.jpg)

The photograph records the lab arrangement. The intended mapping in the reconstructed sketch is D7 (TRIG), D6 (ECHO), D9 (servo signal) and D10 (LED).

```text
Arduino Uno                         HC-SR04
5V ───────────────────────────────── VCC
GND ──────────────────────────────── GND
D7 ───────────────────────────────── TRIG
D6 ───────────────────────────────── ECHO

Arduino Uno                         SG90
D9 ───────────────────────────────── Orange (signal)
GND ────────────────────┬─────────── Brown (ground)
                       │
External 5V supply     │
GND ───────────────────┘
+5V ──────────────────────────────── Red (power)

Arduino D10 ── Resistor ── LED anode
Arduino GND ─────────────── LED cathode
```

## Power configuration

The lab used the Arduino USB-powered 5 V connection to distribute power through a breadboard. Peak servo current and supply margin were not measured.

For reproduction, use a regulated 5 V servo supply rated for the actual motor's peak current; connect its ground to Arduino GND. Do not connect the external supply positive terminal to the USB-powered Arduino's 5 V pin. Disconnect power before changing connections.

The LED resistor value was not recorded. Select an appropriate current-limiting resistor based on the LED characteristics and verify its value.
