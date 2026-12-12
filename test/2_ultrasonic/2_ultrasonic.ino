// ULTRASONIC TEST
// TRIG=D2  ECHO=D3  VCC=5V  GND=GND
// Serial Monitor 9600. Move your hand in front of the sensor.

const int TRIG = 2, ECHO = 3;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);

  if (t == 0) {
    Serial.println("No echo (too far, or check wires)");
  } else {
    Serial.print("Distance: ");
    Serial.print(t / 58);
    Serial.println(" cm");
  }
  delay(500);
}
