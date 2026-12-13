#include <Arduino.h>
#include <Wire.h>

// PCF8574 backpack: RS=P0, RW=P1, E=P2, light=P3, D4..D7=P4..P7.
const byte address = 0x27;
const byte enablePin = 0x04;
const byte light = 0x08;

void nibble(byte value) {
  Wire.beginTransmission(address);
  Wire.write(value | light);
  Wire.write(value | light | enablePin);
  Wire.write(value | light);
  Wire.endTransmission();
  delayMicroseconds(60);
}

void sendByte(byte value, bool data) {
  const byte mode = data ? 1 : 0;
  nibble((value & 0xf0) | mode);
  nibble((value << 4) | mode);
}

void writeText(const char *text) {
  while (*text) {
    sendByte(*text++, true);
  }
}

void setup() {
  Wire.begin();
  delay(60);
  nibble(0x30);
  delay(5);
  nibble(0x30);
  delay(1);
  nibble(0x30);
  nibble(0x20);
  sendByte(0x28, false);
  sendByte(0x0c, false);
  sendByte(0x06, false);
  sendByte(0x01, false);
  delay(3);
  writeText("UNO / A0");
}

void loop() {
  char line[17];
  snprintf(line, sizeof(line), "ADC %4d", analogRead(A0));
  sendByte(0xc0, false);
  writeText(line);
  delay(250);
}
