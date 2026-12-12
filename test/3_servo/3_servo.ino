// SERVO TEST
// Signal=D9  Red=5V  Brown/Black=GND
// Serial Monitor 9600. Servo turns by itself.

#include <Servo.h>

Servo servo;

void go(int angle, const char *name) {
  Serial.print(name);
  Serial.print("  angle ");
  Serial.println(angle);
  servo.write(angle);
  delay(1500);
}

void setup() {
  Serial.begin(9600);
  servo.attach(9);
}

void loop() {
  go(90, "CENTER");
  go(150, "LEFT");
  go(90, "CENTER");
  go(30, "RIGHT");
}
