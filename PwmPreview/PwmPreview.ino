#include <Arduino.h>

const byte led = 9;

void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int duty = analogRead(A0) / 4;
  analogWrite(led, duty);
  Serial.println(duty);
  delay(50);
}
