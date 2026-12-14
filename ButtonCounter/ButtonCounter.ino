#include <Arduino.h>
#include "Debouncer.h"

const byte buttonPin = 2;
Debouncer button;
unsigned long presses = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("ms,presses"));
}

void loop() {
  const unsigned long now = millis();
  if (button.update(digitalRead(buttonPin) == LOW, now)) {
    ++presses;
    digitalWrite(LED_BUILTIN, (presses & 1) ? HIGH : LOW);
    Serial.print(now);
    Serial.print(',');
    Serial.println(presses);
  }
}
