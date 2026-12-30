#include <Servo.h>

Servo motor;

const int trigPin = 7;
const int echoPin = 6;
const int ledPin = 10;
const int servoPin = 9;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);

  motor.attach(servoPin);
  motor.write(0);

  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000);
  float distance = duration * 0.0343 / 2.0;

  // A zero duration indicates an echo timeout, not a zero-distance target.
  Serial.println(distance);

  // Preserve the last command between thresholds or on a timeout.
  // This is the reconstructed behavior; timeout response was not verified.
  if (duration > 0 && distance <= 10) {
    motor.write(90);
    digitalWrite(ledPin, HIGH);
  } else if (duration > 0 && distance >= 12) {
    motor.write(0);
    digitalWrite(ledPin, LOW);
  }

  delay(100);
}
