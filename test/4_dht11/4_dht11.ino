// TEMPERATURE + HUMIDITY TEST (DHT11)
// DATA=D4  VCC=5V  GND=GND
// Serial Monitor 9600. No library needed.

const int PIN = 4;

// wait while pin stays at "level". returns time in microseconds, or -1 if stuck
long waitWhile(int level) {
  unsigned long start = micros();
  while (digitalRead(PIN) == level) {
    if (micros() - start > 200) return -1;
  }
  return micros() - start;
}

bool readDHT(byte d[5]) {
  pinMode(PIN, OUTPUT);
  digitalWrite(PIN, LOW);
  delay(20);
  pinMode(PIN, INPUT_PULLUP);
  delayMicroseconds(10);

  noInterrupts();
  bool ok = waitWhile(HIGH) >= 0 && waitWhile(LOW) >= 0 && waitWhile(HIGH) >= 0;
  for (int i = 0; ok && i < 40; i++) {
    ok = waitWhile(LOW) >= 0;
    long high = waitWhile(HIGH);
    if (high < 0) ok = false;
    d[i / 8] = (d[i / 8] << 1) | (high > 45);
  }
  interrupts();

  return ok && (byte)(d[0] + d[1] + d[2] + d[3]) == d[4];
}

void setup() {
  Serial.begin(9600);
  Serial.println("DHT11 test");
}

void loop() {
  delay(2000);
  byte d[5] = {0};
  if (!readDHT(d)) {
    Serial.println("Read failed. Check wires.");
    return;
  }
  Serial.print("Temperature: ");
  Serial.print(d[2]);
  Serial.print(" C   Humidity: ");
  Serial.print(d[0]);
  Serial.println(" %");
}
