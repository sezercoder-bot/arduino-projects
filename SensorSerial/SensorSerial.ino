#include <Arduino.h>

void setup() {
  Serial.begin(9600);
  Serial.println(F("ms,adc"));
}

void loop() {
  unsigned long total = 0;
  for (int i = 0; i < 16; ++i) {
    total += analogRead(A0);
  }
  Serial.print(millis());
  Serial.print(',');
  Serial.println(total / 16);
  delay(250);
}
