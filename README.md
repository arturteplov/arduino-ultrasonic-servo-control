# Arduino Uno — Ultrasonic Distance Sensing and Servo Control

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![HC-SR04](https://img.shields.io/badge/Sensor-HC--SR04-475569)
![SG90](https://img.shields.io/badge/Actuator-SG90-475569)

**Lab:** Fab Lab Heliópolis, São Paulo, Brazil · 30 December 2026

Arduino-based distance measurement and automatic actuator control using an HC-SR04 ultrasonic sensor and SG90 servomotor. The system processes echo measurements, applies distance-dependent switching logic and controls mechanical position and digital outputs.

## Demonstration

![Ultrasonic sensor triggering SG90 servo motion](media/servo-demo.gif)

### Stage 1 — Ultrasonic distance measurement

https://github.com/user-attachments/assets/d88a4629-8731-48d1-bf9b-9f0fc8aa0824

The initial configuration consists of an Arduino Uno and an HC-SR04 ultrasonic sensor, without a connected servomotor.

Arduino sends a 10 µs trigger pulse to the sensor. A piezoelectric transducer converts electrical excitation into ultrasonic waves. These waves propagate through the air, reflect from an object and return to the receiving transducer, which converts mechanical vibrations into an electrical signal.

Distance is calculated from the round-trip propagation time:

```math
d=\frac{vt}{2}
```

Here, $d$ is distance, $v$ is the speed of sound (approximately 343 m/s at room temperature), and $t$ is the measured echo duration. The division by two accounts for the outward and return paths.

| Distance | Calculated echo duration |
| :--- | ---: |
| 5 cm | 292 µs |
| 10 cm | 583 µs |
| 12 cm | 700 µs |
| 20 cm | 1,166 µs |
| 100 cm | 5,831 µs |

The table contains theoretical values calculated using the assumed speed of sound. The Arduino converts the measured duration in microseconds to centimetres and sends the result to the Serial Monitor at 9600 baud.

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

The servomotor converts electrical energy into mechanical rotation through electromagnetic interaction. Under a simplified motor and gear-train model, motor torque is proportional to current, and gear reduction increases output torque:

```math
\tau_m=k_t I_m
```

```math
\tau_{\mathrm{out}}\approx\eta G\tau_m
```

Here, $k_t$ is the motor torque constant, $I_m$ is motor current, $G$ is the gear reduction ratio, and $\eta$ is transmission efficiency. An internal position-feedback mechanism regulates the shaft position.

The commanded angular displacement between the two positions is

```math
\Delta\theta=90^\circ=\frac{\pi}{2}\,\mathrm{rad}.
```

The nominal electrical supply is 5 V. Input power is

```math
P_{\mathrm{in}}=VI_{\mathrm{in}}=5I_{\mathrm{in}}.
```

Motor current, actual output torque and angular accuracy were not measured.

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

```text
Electrical excitation
         ↓
Piezoelectric transduction
         ↓
Acoustic wave propagation
         ↓
Reflection and echo detection
         ↓
Electrical signal acquisition
         ↓
Distance computation
         ↓
Threshold-based control logic
         ↓
Electromagnetic torque generation
         ↓
Gear transmission
         ↓
Mechanical angular displacement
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

[Hardware photographs and power notes](docs/hardware.md)

## Integration and fault diagnosis

| Symptom | Investigation | Outcome |
| :--- | :--- | :--- |
| External LED did not illuminate | Replaced LED and resistor; retested the digital output. | LED operation restored after component substitution; individual root cause undetermined. |
| Sensor repeatedly reported 0.0 cm | Substituted a second sensor; simplified the wiring to direct connections. | The fault persisted after sensor substitution. |
| Missing echo pulses | Checked power, ground and signal pin assignments against the firmware. | Corrected connections; changing distance readings were restored. |
| Servo integration | Distributed power and ground, connected the control signal and uploaded the servo-control sketch. | Observed servo movement corresponding to proximity. |

A zero-duration echo measurement indicates a timeout, not an object at zero distance.

## Firmware

[ultrasonic_servo_control.ino](firmware/ultrasonic_servo_control/ultrasonic_servo_control.ino)

1. Open the sketch in Arduino IDE.
2. Select **Arduino Uno** and the connected USB port.
3. Upload the sketch and open Serial Monitor at **9600 baud**.

## Verification

Observed: digital LED output, changing distance measurements and approximately 90° servo movement.

**Further verification:** measurement accuracy, power consumption, switching repeatability, endurance and fault recovery.

[Verification record and proposed test procedure](docs/verification.md)

## Session notes

Developed and tested at Fab Lab Heliópolis, São Paulo, in collaboration with Douglas, who contributed to circuit assembly, hardware integration and troubleshooting.

AI tools were used for programming, troubleshooting and translation.

Thanks to Fab Lab Heliópolis for the laboratory access, equipment and technical guidance.
