#include <Servo.h>

Servo motor;

void setup() {
  pinMode(7, OUTPUT);
  pinMode(6, INPUT);
  pinMode(10, OUTPUT);

  motor.attach(9);
  motor.write(0);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(7, LOW);
  delayMicroseconds(2);
  digitalWrite(7, HIGH);
  delayMicroseconds(10);
  digitalWrite(7, LOW);

  unsigned long duration = pulseIn(6, HIGH, 30000);
  float distance = duration * 0.0343 / 2.0;

  Serial.println(distance);

  if (duration > 0 && distance <= 10) {
    motor.write(90);
    digitalWrite(10, HIGH);
  } else if (duration > 0 && distance >= 12) {
    motor.write(0);
    digitalWrite(10, LOW);
  }

  delay(100);
}
