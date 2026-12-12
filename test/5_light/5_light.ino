// LIGHT SENSOR TEST (LDR module)
// DO=A3  VCC=5V  GND=GND
// Serial Monitor 9600. Cover the sensor, then shine light on it.
// If value never changes, turn the blue knob.

void setup() {
  Serial.begin(9600);
  pinMode(A3, INPUT);
}

void loop() {
  Serial.print("Light pin: ");
  Serial.println(digitalRead(A3) ? "HIGH" : "LOW");
  delay(500);
}
