#include <Arduino.h>
#include "Alarm.h"

Alarm level;
uint32_t previous;

void setup() {
  Serial.begin(9600);
  Serial.println(F("ms,adc"));
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  const uint32_t now = millis();
  if (uint32_t(now - previous) < 100) return;
  previous = now;
  level.push(analogRead(A0));
  if (!level.ready()) return;
  digitalWrite(LED_BUILTIN, level.active() ? HIGH : LOW);
  Serial.print(now);
  Serial.print(',');
  Serial.println(level.average());
}
