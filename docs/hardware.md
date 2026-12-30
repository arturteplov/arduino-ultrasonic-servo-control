# Hardware and connections

## Assembly

![Bench assembly](../media/assembly.jpg)

## Components

| HC-SR04 — ultrasonic transducer module | SG90 — microservo and output horn |
| :---: | :---: |
| ![HC-SR04 pin labels](../media/hc-sr04.jpg) | ![SG90 servo](../media/sg90.jpg) |

## Arduino Uno pin connections

![Arduino pin headers](../media/arduino-wiring.jpg)

The photograph records the lab arrangement. The pin mapping in the saved sketch is D7 (TRIG), D6 (ECHO), D9 (servo signal) and D10 (LED).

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

The prototype uses USB-supplied 5 V power. For sustained operation, use a separate regulated 5 V servo supply sized for peak current, with a common ground. Keep the external supply's positive output separate from the Arduino USB 5 V rail. Disconnect power before changing connections. The LED requires an appropriately rated current-limiting resistor.
