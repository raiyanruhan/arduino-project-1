// MOTORS TEST
// ENA=D5  IN1=D7  IN2=D8   (left motor)
// ENB=D6  IN3=D10 IN4=D11  (right motor)
// LIFT WHEELS OFF THE TABLE FIRST.
// Serial Monitor 9600. Type g and press Enter to start.

const int ENA = 5, IN1 = 7, IN2 = 8;
const int ENB = 6, IN3 = 10, IN4 = 11;
const int SPEED = 180;   // 0 to 255

void motor(int en, int a, int b, int dir) {   // dir: 1 forward, -1 back, 0 stop
  digitalWrite(a, dir == 1);
  digitalWrite(b, dir == -1);
  analogWrite(en, dir == 0 ? 0 : SPEED);
}

void step(const char *name, int left, int right) {
  Serial.println(name);
  motor(ENA, IN1, IN2, left);
  motor(ENB, IN3, IN4, right);
  delay(2000);
  motor(ENA, IN1, IN2, 0);
  motor(ENB, IN3, IN4, 0);
  delay(1000);
}

void setup() {
  Serial.begin(9600);
  int pins[] = {ENA, IN1, IN2, ENB, IN3, IN4};
  for (int p : pins) pinMode(p, OUTPUT);
  Serial.println("Motor test. Lift wheels. Type g to start.");
}

void loop() {
  if (Serial.read() != 'g') return;
  step("LEFT forward", 1, 0);
  step("LEFT backward", -1, 0);
  step("RIGHT forward", 0, 1);
  step("RIGHT backward", 0, -1);
  step("BOTH forward", 1, 1);
  step("BOTH backward", -1, -1);
  Serial.println("Done. Type g to run again.");
}
