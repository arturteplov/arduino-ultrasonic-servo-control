# Verification record — 30 December 2026

Location: Fab Lab Heliópolis, São Paulo.

## Observations

| ID | Test | Observed outcome | Status |
|---|---|---|---|
| T01 | External LED under digital output control | LED blinked after changing the LED and resistor | Observed |
| T02 | Change blink pattern and delay | User confirmed the delay was present | Observed |
| T03 | Read HC-SR04 echo via Serial Monitor | Repeated zero values before wiring correction | Fault observed |
| T04 | Substitute the sensor | Zero values persisted | Fault persisted |
| T05 | Correct wiring against firmware pin assignments | User confirmed the distance sensing worked | Observed |
| T06 | Proximity-triggered SG90 actuation | User reported approximately 90° rotation | Observed |
| T07 | Return to exactly 0° at the upper threshold | No separate result recorded | Not verified |
| T08 | LED and servo operate together at thresholds | No separate result recorded | Not verified |
| T09 | Twenty repeated cycles | No test result recorded | Not verified |
| T10 | Supply voltage and current under load | No readings recorded | Not verified |
| T11 | Measurement accuracy against physical reference | No measurements recorded | Not verified |
| T12 | Startup, timeout and disconnected sensor behavior | No physical test result recorded | Not verified |

Observations are based on the session account. No calibrated measurements, test-cycle counts, or reliability statistics were recorded. The photographs and recordings document the bench setup and observed behavior. The original Arduino IDE sketch is archived in the repository without code changes.

## Next verification session

1. Measure actual distance with a ruler at 5, 10, 12, 20 and 30 cm; record the serial output.
2. Check 10/12 cm switching thresholds and behavior between them.
3. Repeat 20 approach/withdrawal cycles and record every failure.
4. Verify startup, sensor timeout, disconnection and recovery with a suitable supply and supervision.
5. Check supply voltage and peak-current margin during servo motion; record instrument settings and results.

Do not infer an individual failed LED component from simultaneous substitution. Do not infer industrial or safety-rated reliability from a single successful demonstration.
