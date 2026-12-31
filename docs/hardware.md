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

The diagram shows the logical connections used in the lab. The breadboard distributed power to the sensor and servo.

```text
Arduino Uno (USB-powered)
    │
    ├── 5 V ─────┬── HC-SR04 VCC
    │            └── SG90 red (power)
    │
    ├── GND ─────┬── HC-SR04 GND
    │            └── SG90 brown (ground)
    │
    ├── D7 ───────── HC-SR04 TRIG
    ├── D6 ───────── HC-SR04 ECHO
    ├── D9 ───────── SG90 orange (signal)
    └── D10 ──────── Resistor → LED → GND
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

Motor current, torque constant, gear ratio, transmission efficiency and output torque were not measured during the lab session.
