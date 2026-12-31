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

The diagram below shows the recommended external servo supply. The lab prototype used the Arduino USB-supplied 5 V rail for the servo.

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

The lab prototype used USB-supplied 5 V power. For sustained operation, use a separate regulated 5 V servo supply sized for peak current, with a common ground. Keep the external supply's positive output separate from the Arduino USB 5 V rail. Disconnect power before changing connections. The LED requires an appropriately rated current-limiting resistor.

## SG90 motor and gear-train model

The servomotor converts electrical energy into mechanical rotation through electromagnetic interaction. Under a simplified motor and gear-train model, motor torque is proportional to current, and gear reduction increases output torque:

```math
\tau_m=k_t I_m
```

```math
\tau_{\mathrm{out}}\approx\eta G\tau_m
```

Here, $k_t$ is the motor torque constant, $I_m$ is motor current, $G$ is the gear reduction ratio, and $\eta$ is transmission efficiency. An internal position-feedback mechanism regulates the shaft position.

This simplified model describes the actuator's physical principles. Motor current, torque constant, gear ratio, transmission efficiency and output torque were not measured during the lab session.
