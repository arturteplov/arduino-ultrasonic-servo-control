

https://github.com/user-attachments/assets/e4d45a0a-e5a8-46cd-8d24-b20eed447e45



https://github.com/user-attachments/assets/d88a4629-8731-48d1-bf9b-9f0fc8aa0824

# Arduino Uno — Ultrasonic Distance Sensing and Servo Control

![Arduino Uno](https://img.shields.io/badge/Arduino-Uno-00878F?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Firmware-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![HC-SR04](https://img.shields.io/badge/Sensor-HC--SR04-475569)
![SG90](https://img.shields.io/badge/Actuator-SG90-475569)

**Lab:** Fab Lab Heliópolis, São Paulo, Brazil · 30 December 2026

Arduino-based distance measurement and automatic actuator control using an HC-SR04 ultrasonic sensor and SG90 servomotor. The system processes echo measurements, applies distance-dependent switching logic and controls mechanical position and digital outputs.

## Demonstration

[![Ultrasonic sensor triggering SG90 servo motion](media/servo-demo.gif)](media/servo-actuation.mp4)

| Recording | Observation |
| :--- | :--- |
| [Ultrasonic sensing](media/ultrasonic-sensing.mp4) | Distance readings change in the Arduino Serial Monitor. |
| [Servo actuation](media/servo-actuation.mp4) | The microservo responds to an object approaching the sensor. |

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

The HC-SR04 transmits an ultrasonic pulse and returns an electrical pulse whose duration represents the echo's round-trip travel time. At an assumed sound speed of approximately 343 m/s:

```text
distance_cm = echo_duration_us × 0.0343 / 2
```

The Arduino measures the echo pulse duration, computes the distance and commands the servo position. The SG90 uses an internal position-feedback mechanism to drive the output shaft toward the commanded angle.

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

The firmware implements 10 cm activation and 12 cm release thresholds, commanding servo positions of 90° and 0°, respectively. The previous output state is retained within the hysteresis interval and during echo timeouts.

## Verification

Observed: digital LED output, changing distance measurements and approximately 90° servo movement.

**Further verification:** measurement accuracy, power consumption, switching repeatability, endurance and fault recovery.

[Verification record and proposed test procedure](docs/verification.md)

## Session notes

Developed and tested at Fab Lab Heliópolis, São Paulo, in collaboration with Douglas, who contributed to circuit assembly, hardware integration and troubleshooting.

AI tools were used for programming, troubleshooting and translation. The photographs and recordings are from the session; the original recording audio is retained.

Thanks to Fab Lab Heliópolis for the laboratory access, equipment and technical guidance.
