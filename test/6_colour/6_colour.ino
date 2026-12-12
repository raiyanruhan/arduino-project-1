// COLOUR SENSOR TEST (TCS3200)
// S2=A0  S3=A1  OUT=A2  S0=5V  S1=GND  OE=GND  VCC=5V  GND=GND
// Serial Monitor 9600. Hold coloured paper 1-2 cm away.
// SMALLER number = MORE of that colour.

const int S2 = A0, S3 = A1, OUT = A2;

long readColour(int s2, int s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(20);
  return pulseIn(OUT, LOW, 100000);
}

void setup() {
  Serial.begin(9600);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(OUT, INPUT);
}

void loop() {
  long r = readColour(LOW, LOW);
  long g = readColour(HIGH, HIGH);
  long b = readColour(LOW, HIGH);

  if (r == 0 || g == 0 || b == 0) {
    Serial.println("No signal. Check wires.");
  } else {
    Serial.print("R=");   Serial.print(r);
    Serial.print("  G="); Serial.print(g);
    Serial.print("  B="); Serial.print(b);
    Serial.print("  -> ");
    if (r < g && r < b)      Serial.println("RED?");
    else if (g < r && g < b) Serial.println("GREEN?");
    else                     Serial.println("BLUE?");
  }
  delay(700);
}
