# Arduino Uno — Ultrasonic Distance Sensing and Servo Control

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![HC-SR04](https://img.shields.io/badge/Sensor-HC--SR04-475569)
![SG90](https://img.shields.io/badge/Actuator-SG90-475569)

**Lab:** Fab Lab Heliópolis, São Paulo, Brazil · 30 December 2026

Embedded control system integrating ultrasonic time-of-flight measurement, digital pulse timing and electromechanical actuation using an Arduino Uno, HC-SR04 ultrasonic sensor and SG90 servomotor. C++ firmware implements distance-dependent servo positioning, hysteresis and timeout handling.

## Demonstration

![Ultrasonic sensor triggering SG90 servo motion](media/servo-demo.gif)

### Stage 1 — Ultrasonic distance measurement

https://github.com/user-attachments/assets/d88a4629-8731-48d1-bf9b-9f0fc8aa0824

The initial configuration consists of an Arduino Uno and an HC-SR04 ultrasonic sensor, without a connected servomotor.

Arduino sends a 10 µs trigger pulse. The HC-SR04 transmits ultrasonic waves using a piezoelectric transducer; a receiving transducer converts the reflected waves into an electrical signal.

Distance is calculated from the round-trip propagation time:

```math
d=\frac{vt}{2}
```

Here, $d$ is distance, $v$ is the speed of sound (approximately 343 m/s at room temperature), and $t$ is the measured echo duration. The division by two accounts for the outward and return paths.

In the firmware, 343 m/s is expressed as 0.0343 cm/µs, and `duration` is the echo pulse duration in microseconds:

```cpp
float distance = duration * 0.0343 / 2.0;
```

| Distance | Calculated echo duration |
| :--- | ---: |
| 5 cm | 292 µs |
| 10 cm | 583 µs |
| 12 cm | 700 µs |
| 20 cm | 1,166 µs |
| 100 cm | 5,831 µs |

The table gives calculated rather than measured values. Arduino outputs measured distances to the Serial Monitor at 9600 baud.

[Download ultrasonic sensing (MP4)](media/ultrasonic-sensing.mp4?raw=true)

### Stage 2 — Electromechanical actuation and control

https://github.com/user-attachments/assets/e4d45a0a-e5a8-46cd-8d24-b20eed447e45

The configuration is extended with an SG90 microservo and its servo horn. An external LED provides a digital output. The distance measurements generated in Stage 1 become inputs to the actuator-control algorithm.

The firmware implements two switching thresholds for valid echo measurements:

| Measured distance $d$ | Commanded angle $\theta_{\mathrm{cmd}}$ |
| :--- | :--- |
| $d\leq 10$ cm | $90^\circ$ |
| $10<d<12$ cm | $\theta_{\mathrm{previous}}$ |
| $d\geq 12$ cm | $0^\circ$ |

The resulting hysteresis interval is

```math
\Delta d=12-10=2\,\mathrm{cm}.
```

This reduces repeated switching when measurements fluctuate near the activation threshold. The firmware commands the LED on or off at the respective thresholds and retains the previous output state during an echo timeout.

The SG90 uses an electric motor, reduction gears and internal position feedback to move the output shaft toward the commanded angle.

The commanded angular displacement between the two positions is

```math
\Delta\theta=90^\circ=\frac{\pi}{2}\,\mathrm{rad}.
```

The nominal electrical supply is 5 V. Input power is

```math
P_{\mathrm{in}}=VI_{\mathrm{in}}=5I_{\mathrm{in}}.
```

Supply current and angular accuracy were not measured.

[Download servo actuation (MP4)](media/servo-actuation.mp4?raw=true)

## System architecture

```mermaid
flowchart LR
    O["Object"] -->|"Ultrasonic echo"| S["HC-SR04"]
    S <-->|"TRIG / ECHO"| A["Arduino Uno"]
    A -->|"Position command"| M["SG90 servo"]
    A -->|"Digital output"| L["LED + resistor"]
    A -->|"USB serial: 9600 baud"| P["Serial Monitor"]
    classDef sensor fill:#dceef5,stroke:#367888,color:#173746
    classDef controller fill:#d7ece9,stroke:#00878f,color:#163b3d
    classDef output fill:#fff0d5,stroke:#ad7e32,color:#563d18
    class S sensor
    class A controller
    class M,L output
```

### Physical and computational sequence

```mermaid
flowchart TD
    AC["<b>ACOUSTICS</b><br/>Ultrasonic propagation and reflection<br/>40 kHz (nominal) · v ≈ 343 m/s"]
    TR["<b>PIEZOELECTRIC TRANSDUCTION</b><br/>Reflected sound → electrical signal<br/>HC-SR04 digital ECHO pulse"]
    CP["<b>COMPUTATION</b><br/>Time-of-flight calculation<br/>d = vt / 2"]
    CT["<b>CONTROL LOGIC</b><br/>d ≤ 10 cm → 90° · d ≥ 12 cm → 0°<br/>Between thresholds or timeout → retain previous command"]
    EM["<b>ELECTROMECHANICS</b><br/>SG90 servo positioning<br/>Electrical energy → mechanical rotation"]
    AC --> TR --> CP --> CT --> EM
    classDef acoustic fill:#dceef5,stroke:#367888,color:#173746,stroke-width:1.2px
    classDef compute fill:#d7ece9,stroke:#00878f,color:#163b3d,stroke-width:1.2px
    classDef control fill:#dedff6,stroke:#7775b9,color:#3f3c77,stroke-width:1.2px
    classDef motion fill:#fff0d5,stroke:#ad7e32,color:#563d18,stroke-width:1.2px
    class AC,TR acoustic
    class CP compute
    class CT control
    class EM motion
```

## Hardware configuration

| Component | Arduino connection |
| :--- | :--- |
| HC-SR04 VCC | 5 V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D7 |
| HC-SR04 ECHO | D6 |
| SG90 signal (orange) | D9 |
| SG90 power (red) | Regulated 5 V supply |
| SG90 ground (brown) | Shared GND |
| External LED | D10 through a current-limiting resistor; cathode to GND |
| Serial communication | USB, 9600 baud |

[Hardware photographs, power notes and motor model](docs/hardware.md)

## Integration and fault diagnosis

| Symptom | Investigation | Outcome |
| :--- | :--- | :--- |
| External LED did not illuminate | Replaced LED and resistor; retested the digital output. | LED operation restored after replacing the LED and resistor. |
| Sensor repeatedly reported 0.0 cm | Substituted a second sensor; checked jumper connections against firmware pin assignments. | Sensor replacement did not resolve the issue. Correcting the jumper connections restored distance measurements. |
| Servo integration | Distributed power and ground, connected the control signal and uploaded the servo-control sketch. | Observed servo movement corresponding to proximity. |

`pulseIn()` returns `0` if no complete echo pulse is detected within 30 ms. This is a timeout, not a measurement of 0 cm. The firmware's `duration > 0` condition prevents a timeout from triggering the 90° servo command.

## Firmware

[ultrasonic_servo_control.ino](firmware/ultrasonic_servo_control/ultrasonic_servo_control.ino)

1. Open the sketch in Arduino IDE.
2. Select **Arduino Uno** and the connected USB port.
3. Upload the sketch and open Serial Monitor at **9600 baud**.

## Verification

Observed: digital LED output, changing distance measurements and approximately 90° servo movement.

**Further verification:** measurement accuracy, power consumption, switching repeatability, endurance and fault recovery.

[Verification record](docs/verification.md)

## Acknowledgements

Thanks to Douglas at Fab Lab Heliópolis, São Paulo, for facilitating laboratory access, providing equipment and collaborating on circuit assembly, programming, hardware integration and troubleshooting.

AI tools were used for programming, troubleshooting and translation.
