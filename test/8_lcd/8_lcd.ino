// LCD TEST (I2C 16x2)
// SDA=A4  SCL=A5  VCC=5V  GND=GND
// Serial Monitor 9600. Finds the LCD and writes HELLO ROVER on it. No library needed.
// Screen lit but blank? Turn the small screw on the back of the LCD.

#include <Wire.h>

byte addr = 0;

void put(byte v) {
  Wire.beginTransmission(addr);
  Wire.write(v);
  Wire.endTransmission();
}

void nibble(byte v) {
  put(v | 0x04);   // enable on
  delayMicroseconds(1);
  put(v);          // enable off
  delayMicroseconds(50);
}

void send(byte v, byte isText) {
  byte flags = 0x08 | isText;   // 0x08 = backlight
  nibble((v & 0xF0) | flags);
  nibble((v << 4) | flags);
  delay(2);
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  for (byte a = 8; a < 120; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found device at 0x");
      Serial.println(a, HEX);
      addr = a;
    }
  }
  if (addr == 0) {
    Serial.println("LCD not found. Check wires.");
    return;
  }

  delay(50);
  nibble(0x38); delay(5);
  nibble(0x38); delay(1);
  nibble(0x38);
  nibble(0x28);
  send(0x28, 0);   // 2 lines
  send(0x0C, 0);   // screen on
  send(0x01, 0);   // clear
  for (const char *s = "HELLO ROVER"; *s; s++) send(*s, 1);
  Serial.println("Text sent. Look at the LCD.");
}

void loop() {}
