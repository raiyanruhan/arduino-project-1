// BLUETOOTH TEST (HC-05)
// HC-05 TXD -> D12     HC-05 RXD -> D13 through resistors
// Serial Monitor 9600. Pair phone (PIN 1234 or 0000), open a Bluetooth terminal app.
// Type on phone -> shows on computer. Type on computer -> shows on phone.

#include <SoftwareSerial.h>

SoftwareSerial bt(12, 13);   // (receive, send)

void setup() {
  Serial.begin(9600);
  bt.begin(9600);
  Serial.println("Bluetooth test. Send something from phone.");
  bt.println("Hello from rover");
}

void loop() {
  if (bt.available())     Serial.write(bt.read());
  if (Serial.available()) bt.write(Serial.read());
}
