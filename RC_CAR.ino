/*
 * RC_CAR - phone / PC controlled RC car (HC-05 Bluetooth)
 *
 * Manual : F B L R  drive | G H I J  veer | S stop | 0-9 q  speed | W U w  head
 * Stunts : K brake  D donut  Z 180-flick  M boost  O drift-L  P drift-R
 * Auto   : Y scan-then-stunt | X auto show | C creature mode
 *          (any drive/stunt key aborts a running routine)
 *
 * Safety : ultrasonic auto-brake when driving forward into an obstacle
 *
 * Coming next: step 4 - Bluetooth failsafe (auto-stop on signal loss)
 *
 * Send single chars over Bluetooth serial at 9600 (PuTTY, or an app with
 * custom buttons like "Bluetooth Electronics").
 *
 * LIBRARY NOTE:
 *   Uses <ServoTimer2Plus.h>, NOT <Servo.h>.
 *   <Servo.h> uses Timer1, which disables analogWrite() on pins 9 & 10 -
 *   those are enA / enB, our motor speed pins. ServoTimer2Plus uses Timer2 instead.
 *   Install: Library Manager -> search "ServoTimer2Plus"
 *            (or https://github.com/nabontra/ServoTimer2Plus -> Add .ZIP Library)
 *   ServoTimer2Plus.write() takes MICROSECONDS (approx 544-2400), not degrees.
 *
 * UPLOAD NOTE:
 *   HC-05 shares D0/D1 with USB. Unplug the HC-05 wire from D0 (Arduino RX)
 *   before uploading, plug it back after.
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ServoTimer2Plus.h>

// ---------------- L298N motor driver ----------------
const int enA = 9,  in1 = 8, in2 = 7;   // motor A  (one side)
const int enB = 10, in3 = 5, in4 = 4;   // motor B  (other side)

// ---------------- HC-SR04 ----------------
const int trigPin = 2;
const int echoPin = 3;

// ---------------- servo head ----------------
const int servoPin    = A2;
const int SERVO_CENTER = 1500;   // us
const int SERVO_LEFT   = 2100;   // us  (trim after testing)
const int SERVO_RIGHT  = 900;    // us  (trim after testing)
ServoTimer2Plus headServo;

// ---------------- LCD (I2C on A4/A5) ----------------
LiquidCrystal_I2C lcd(0x27, 16, 2);   // try 0x3F if screen stays blank

// ---------------- tuning ----------------
const int  BRAKE_DIST = 10;    // cm - stop if obstacle this close while going forward
const int  CLEAR_DIST = 16;    // cm - release brake once obstacle past this (hysteresis)
const unsigned long PING_INTERVAL  = 60;    // ms
const unsigned long LCD_INTERVAL   = 200;   // ms
const unsigned long SERVO_INTERVAL = 15;    // ms - servo slew tick
const int  SERVO_SLEW = 30;    // us moved per tick (lower = slower/smoother head)
const int  HEAD_CENTERED_TOL = 200;  // us - within this of center = front ping trusted

// ---------------- autonomous routine tuning ----------------
const int  SCAN_SPIN = 120;                  // spin PWM during the segmented scan
const unsigned long SPIN_45_MS  = 320;       // TUNE: time to rotate 45 deg at SCAN_SPIN
const unsigned long SEG_STOP_MS = 220;       // pause between scan segments (robotic feel)
const int  SAFE_RADIUS  = 45;                // cm clear all round -> big stunt (donut+flick)
const int  TIGHT_RADIUS = 22;                // cm -> spin-only stunt; below this -> no room

// ---------------- state ----------------
char cmd = 'S';          // latched drive command
int  carSpeed = 200;     // 0-255
int  distanceCm = 999;   // last front reading (999 = nothing in range)
bool blocked = false;    // auto-brake engaged
int  servoTarget = SERVO_CENTER;   // where the head wants to be
int  servoPos    = SERVO_CENTER;   // where the head is now (slewed)
bool manualHead  = false;          // true = W/U override, head not tracking wheels
char move = 0;                     // active stunt: 0 none, else K D Z M O P
unsigned long moveStart = 0;

char routine = 0;                  // 0 none, 'Y' scan+stunt, 'X' auto show, 'C' creature
int  rstep = 0;                    // phase index within the routine
unsigned long rstart = 0;          // phase timer origin
int  sector[8];                    // min distance seen in each 45 deg sector during scan
int  scanIdx = 0;                  // sector being filled
int  bestGap = 0;                  // sector index with the most room

unsigned long lastPing  = 0;
unsigned long lastLcd   = 0;
unsigned long lastServo = 0;


void setup() {
  Serial.begin(9600);    // HC-05

  pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  pinMode(trigPin, OUTPUT); pinMode(echoPin, INPUT);

  stopMotors();

  headServo.attach(servoPin);
  headServo.write(SERVO_CENTER);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("Farklin by");
  lcd.setCursor(0, 1); lcd.print("hylithLabs");
  delay(2000);
  lcd.clear();
}


void loop() {
  readCommand();
  pingDistance();
  updateBlock();
  headTrack();
  applyMotion();
  servoUpdate();
  updateLcd();
}


// ==================================================
// Bluetooth input
// ==================================================
void readCommand() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if ((c >= '0' && c <= '9') || c == 'q') {
      setSpeed(c);
    }
    else if (c == 'X' || c == 'Y' || c == 'C') {
      startRoutine(c);   // autonomous routine
    }
    else if (c == 'W') { routine = 0; servoTarget = SERVO_LEFT;   manualHead = true; }
    else if (c == 'U') { routine = 0; servoTarget = SERVO_RIGHT;  manualHead = true; }
    else if (c == 'w' || c == 'u') { routine = 0; servoTarget = SERVO_CENTER; manualHead = true; }
    else if (c=='K' || c=='D' || c=='Z' || c=='M' || c=='O' || c=='P') {
      routine = 0;
      startMove(c);   // stunt
    }
    else {
      cmd = c;         // latch drive command (F B L R G H I J S ...)
      move = 0;        // manual input cancels any running stunt
      routine = 0;     // ... and any autonomous routine
      if (cmd != 'S') manualHead = false;   // any real move -> head tracks wheels again
    }
  }
}

void setSpeed(char c) {
  switch (c) {
    case '0': carSpeed = 0;   break;
    case '1': carSpeed = 40;  break;
    case '2': carSpeed = 70;  break;
    case '3': carSpeed = 95;  break;
    case '4': carSpeed = 120; break;
    case '5': carSpeed = 145; break;
    case '6': carSpeed = 175; break;
    case '7': carSpeed = 200; break;
    case '8': carSpeed = 225; break;
    case '9': carSpeed = 240; break;
    case 'q': carSpeed = 255; break;
  }
}


// ==================================================
// Ultrasonic
// ==================================================
void pingDistance() {
  if (millis() - lastPing < PING_INTERVAL) return;
  lastPing = millis();

  digitalWrite(trigPin, LOW);  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long dur = pulseIn(echoPin, HIGH, 30000);   // 30ms timeout ~ 5m
  if (dur == 0) distanceCm = 999;             // no echo -> treat as clear
  else          distanceCm = (int)(dur * 0.0343 / 2.0);
}

bool isForward(char c) {
  return (c == 'F' || c == 'G' || c == 'I');
}

bool headCentered() {
  return abs(servoPos - SERVO_CENTER) <= HEAD_CENTERED_TOL;
}

void updateBlock() {
  // only trust the front reading when the head is pointing forward
  if (isForward(cmd) && headCentered() && distanceCm <= BRAKE_DIST) {
    blocked = true;
  }
  else if (!isForward(cmd) || distanceCm >= CLEAR_DIST) {
    blocked = false;
  }
}


// ==================================================
// Servo head - follows the wheels (turn right -> head looks right)
// ==================================================
void headTrack() {
  if (routine) return;      // an autonomous routine owns the head
  if (manualHead) return;   // W/U override in effect

  switch (cmd) {
    case 'L': servoTarget = SERVO_LEFT;   break;   // rotate left  -> look left
    case 'R': servoTarget = SERVO_RIGHT;  break;   // rotate right -> look right
    case 'G': servoTarget = SERVO_RIGHT;  break;   // veer (A only) -> flip L/R if wrong
    case 'H': servoTarget = SERVO_RIGHT;  break;
    case 'I': servoTarget = SERVO_LEFT;   break;   // veer (B only) -> flip L/R if wrong
    case 'J': servoTarget = SERVO_LEFT;   break;
    default:  servoTarget = SERVO_CENTER; break;   // F, B, S -> look ahead
  }
}

void servoUpdate() {
  if (millis() - lastServo < SERVO_INTERVAL) return;
  lastServo = millis();

  if      (servoPos < servoTarget) servoPos = min(servoPos + SERVO_SLEW, servoTarget);
  else if (servoPos > servoTarget) servoPos = max(servoPos - SERVO_SLEW, servoTarget);

  headServo.write(servoPos);
}


// ==================================================
// Motion  (mapping kept identical to original RC_CAR.ino)
// ==================================================
void setDir(int a1, int a2, int b1, int b2) {
  digitalWrite(in1, a1); digitalWrite(in2, a2);
  digitalWrite(in3, b1); digitalWrite(in4, b2);
}

void drive(int l, int r) {
  analogWrite(enA, l);
  analogWrite(enB, r);
}

void stopMotors() {
  setDir(LOW, LOW, LOW, LOW);
  drive(0, 0);
}

// ==================================================
// Stunts  (timed one-shot motor macros, non-blocking)
//   K brake!  D donut  Z 180-flick  M boost  O drift-L  P drift-R
// ==================================================
const char* moveName(char m) {
  switch (m) {
    case 'K': return "BRAKE!";
    case 'D': return "DONUT";
    case 'Z': return "180 FLICK";
    case 'M': return "BOOST";
    case 'O': return "DRIFT L";
    case 'P': return "DRIFT R";
    default:  return "";
  }
}

void startMove(char m) {
  move = m;
  moveStart = millis();
}

void brakeShort() { setDir(HIGH, HIGH, HIGH, HIGH); drive(255, 255); }  // L298N dynamic brake

void runMove() {
  unsigned long t = millis() - moveStart;

  switch (move) {

    case 'K':  // slam brake, then coast
      if (t < 220) brakeShort();
      else { stopMotors(); move = 0; cmd = 'S'; }
      break;

    case 'D':  // donut - spin in place, finish with a brake snap
      if      (t < 1600) { setDir(HIGH, LOW, LOW, HIGH); drive(255, 255); }
      else if (t < 1780) brakeShort();
      else { stopMotors(); move = 0; cmd = 'S'; }
      break;

    case 'Z':  // 180 flick - counter-rotate hard, then brake (tune 550 to real half-turn)
      if      (t < 550) { setDir(LOW, HIGH, HIGH, LOW); drive(255, 255); }
      else if (t < 750) brakeShort();
      else { stopMotors(); move = 0; cmd = 'S'; }
      break;

    case 'M':  // boost - full send, then hand back to whatever cmd was
      if (t < 600 && distanceCm > 15) { setDir(LOW, HIGH, LOW, HIGH); drive(255, 255); }
      else move = 0;
      break;

    case 'O':  // drift left - speed up, kick tail, recover
      if      (t < 350)  { setDir(LOW, HIGH, LOW, HIGH); drive(255, 255); }
      else if (t < 800)  { setDir(HIGH, LOW, LOW, HIGH); drive(150, 255); }
      else if (t < 1050) { setDir(LOW, HIGH, LOW, HIGH); drive(210, 210); }
      else move = 0;
      break;

    case 'P':  // drift right - mirror of O
      if      (t < 350)  { setDir(LOW, HIGH, LOW, HIGH); drive(255, 255); }
      else if (t < 800)  { setDir(LOW, HIGH, HIGH, LOW); drive(255, 150); }
      else if (t < 1050) { setDir(LOW, HIGH, LOW, HIGH); drive(210, 210); }
      else move = 0;
      break;

    default: move = 0; break;
  }
}


// ==================================================
// Autonomous routines  (one keypress -> car performs on its own)
//   Y  scan the room in 45-deg segments, then stunt into the open space
//   X  auto show - fixed choreography, no scan
//   C  creature mode - parks, looks around, reacts, until a drive key
// The servo head is the "eye": snap = focus, tremble = hype, shake = "no".
// ==================================================
void headGlide(int pos) { servoTarget = pos; }                                  // smooth (slewed)
void headSnap(int pos)  { servoTarget = pos; servoPos = pos; headServo.write(pos); }  // instant

int sectorMin() { int m = 999; for (int i = 0; i < 8; i++) if (sector[i] < m) m = sector[i]; return m; }
void pickGap()  { int b = 0; for (int i = 1; i < 8; i++) if (sector[i] > sector[b]) b = i; bestGap = b; }

void startRoutine(char r) {
  routine = r; move = 0; rstep = 0; rstart = millis();
  manualHead = false;
}
void rphase(int s) { rstep = s; rstart = millis(); }

void endRoutine() {
  stopMotors();
  routine = 0; rstep = 0; cmd = 'S';
  headGlide(SERVO_CENTER);
}

void runRoutine() {
  unsigned long t = millis() - rstart;

  // ---------- Y : scan, then stunt into the gap ----------
  if (routine == 'Y') {
    switch (rstep) {

      case 0:  // WAKE - lazy look around
        headGlide(SERVO_LEFT);
        rphase(1);
        break;
      case 1:
        if (t > 1700) { for (int i = 0; i < 8; i++) sector[i] = 999; scanIdx = 0; rphase(2); }
        else if (t > 1200) headGlide(SERVO_CENTER);
        else if (t > 600)  headGlide(SERVO_RIGHT);
        break;

      case 2:  // SCAN - spin one 45-deg segment while sampling
        setDir(HIGH, LOW, LOW, HIGH); drive(SCAN_SPIN, SCAN_SPIN);
        headGlide(((millis() / 140) % 2) ? SERVO_CENTER + 180 : SERVO_CENTER - 180);  // robotic ticks
        if (distanceCm < sector[scanIdx]) sector[scanIdx] = distanceCm;
        if (t >= SPIN_45_MS) { stopMotors(); rphase(3); }
        break;
      case 3:  // hard stop between segments
        if (distanceCm < sector[scanIdx]) sector[scanIdx] = distanceCm;
        if (t >= SEG_STOP_MS) {
          scanIdx++;
          if (scanIdx >= 8) { pickGap(); rphase(4); }
          else rphase(2);
        }
        break;

      case 4:  // THINK - review sweep, then decide
        if      (t < 700)  headGlide(SERVO_LEFT);
        else if (t < 1400) headGlide(SERVO_RIGHT);
        else if (t < 1900) headGlide(SERVO_CENTER);
        else {
          if (sectorMin() < TIGHT_RADIUS) rphase(20);            // boxed in -> dizzy
          else {
            if      (bestGap == 2 || bestGap == 3) headSnap(SERVO_LEFT);
            else if (bestGap == 5 || bestGap == 6) headSnap(SERVO_RIGHT);
            else                                   headSnap(SERVO_CENTER);
            rphase(5);
          }
        }
        break;
      case 5:  // dramatic lock hold
        if (t > 1000) rphase(6);
        break;

      case 6: {  // TURN to face the gap (approx, timed)
        unsigned long turnMs = 0;
        bool turnLeft = true;
        if      (bestGap >= 1 && bestGap <= 4) { turnLeft = true;  turnMs = (unsigned long)bestGap * SPIN_45_MS; }
        else if (bestGap >= 5 && bestGap <= 7) { turnLeft = false; turnMs = (unsigned long)(8 - bestGap) * SPIN_45_MS; }
        if (turnMs == 0 || t >= turnMs) { stopMotors(); rphase(7); }
        else {
          if (turnLeft) setDir(HIGH, LOW, LOW, HIGH);
          else          setDir(LOW, HIGH, HIGH, LOW);
          drive(SCAN_SPIN, SCAN_SPIN);
          headGlide(SERVO_CENTER);   // eye settles forward as body catches up
        }
        break;
      }

      case 7:  // HYPE - excited tremble
        headGlide(((millis() / 70) % 2) ? SERVO_CENTER + 150 : SERVO_CENTER - 150);
        if (t > 500) {
          if (sectorMin() > SAFE_RADIUS) { startMove('D'); rphase(8); }   // donut...
          else                           { startMove('Z'); rphase(9); }   // ...or just flick
        }
        break;
      case 8:  // donut done -> flick
        if (!move) { startMove('Z'); rphase(9); }
        break;
      case 9:  // flick done -> pose
        if (!move) { brakeShort(); rphase(10); }
        break;
      case 10: // POSE
        if (t > 200) { stopMotors(); headGlide(SERVO_CENTER); if (t > 1400) endRoutine(); }
        break;

      case 20: // DIZZY - no room
        headGlide(((millis() / 80) % 2) ? SERVO_LEFT : SERVO_RIGHT);      // shake "no"
        if (t < 450) { setDir(HIGH, LOW, HIGH, LOW); drive(170, 170); }   // small backup
        else stopMotors();
        if (t > 1400) { headGlide(SERVO_CENTER); endRoutine(); }
        break;
    }
    return;
  }

  // ---------- X : auto show ----------
  if (routine == 'X') {
    switch (rstep) {
      case 0: headSnap(SERVO_CENTER); startMove('D'); rphase(1); break;
      case 1: if (!move) { headGlide(SERVO_LEFT); rphase(2); } break;
      case 2: if (t > 300) { startMove('O'); rphase(3); } break;
      case 3: if (!move) { startMove('M'); rphase(4); } break;
      case 4: if (!move) { headGlide(SERVO_RIGHT); startMove('Z'); rphase(5); } break;
      case 5: if (!move) { setDir(HIGH, LOW, HIGH, LOW); drive(210, 210); rphase(6); } break;
      case 6: if (t > 500) { startMove('D'); rphase(7); } break;
      case 7: if (!move) { brakeShort(); rphase(8); } break;
      case 8: if (t > 250) { stopMotors(); headGlide(SERVO_CENTER); rphase(9); } break;
      case 9: if (t > 900) endRoutine(); break;
    }
    return;
  }

  // ---------- C : creature mode ----------
  if (routine == 'C') {
    switch (rstep) {
      case 0: {   // idle - slow head sweep, watch the front
        stopMotors();
        unsigned long p = millis() % 4000;
        int s = (p < 2000) ? map(p, 0, 2000, SERVO_RIGHT, SERVO_LEFT)
                           : map(p, 2000, 4000, SERVO_LEFT, SERVO_RIGHT);
        headGlide(s);
        if (distanceCm < 20) rphase(1);          // too close -> startle
        break;
      }
      case 1:   // STARTLE - jump back, eye snaps forward
        headSnap(SERVO_CENTER);
        if (t < 400) { setDir(HIGH, LOW, HIGH, LOW); drive(180, 180); }
        else { stopMotors(); if (t > 900) rphase(0); }
        break;
    }
    return;
  }
}


// ==================================================
// Motion dispatch  (blocked > routine > stunt > manual command)
// ==================================================
void applyMotion() {
  if (blocked) {          // auto-brake overrides everything
    stopMotors();
    move = 0;
    return;
  }

  if (routine) { runRoutine(); if (move) runMove(); return; }   // routine (may drive a stunt)

  if (move) { runMove(); return; }   // a stunt owns the motors

  switch (cmd) {
    case 'F': setDir(LOW, HIGH, LOW, HIGH); drive(carSpeed, carSpeed); break;  // forward
    case 'B': setDir(HIGH, LOW, HIGH, LOW); drive(carSpeed, carSpeed); break;  // back
    case 'L': setDir(HIGH, LOW, LOW, HIGH); drive(carSpeed, carSpeed); break;  // rotate left
    case 'R': setDir(LOW, HIGH, HIGH, LOW); drive(carSpeed, carSpeed); break;  // rotate right
    case 'G': setDir(LOW, HIGH, LOW, HIGH); drive(carSpeed, 0);        break;  // fwd, A only
    case 'I': setDir(LOW, HIGH, LOW, HIGH); drive(0, carSpeed);        break;  // fwd, B only
    case 'H': setDir(HIGH, LOW, HIGH, LOW); drive(carSpeed, 0);        break;  // back, A only
    case 'J': setDir(HIGH, LOW, HIGH, LOW); drive(0, carSpeed);        break;  // back, B only
    case 'S':
    default:  stopMotors();                                           break;
  }
}


// ==================================================
// LCD status  (no lcd.clear() in loop - it flickers; pad with spaces)
// ==================================================
const char* stateName(char c) {
  switch (c) {
    case 'F': return "FWD";
    case 'B': return "REV";
    case 'L': return "LEFT";
    case 'R': return "RIGHT";
    case 'G': case 'I': return "VEER";
    case 'H': case 'J': return "VEER BK";
    default:  return "STOP";
  }
}

const char* routineName() {
  switch (routine) {
    case 'Y': return "AUTO SCAN";
    case 'X': return "AUTO SHOW";
    case 'C': return "CREATURE";
    default:  return "";
  }
}

// servo head as an eye - a face per routine phase
const char* routineFace() {
  if (routine == 'Y') {
    switch (rstep) {
      case 0: case 1:  return "-_-";
      case 2: case 3:  return "o o";
      case 4: case 5:  return "o.o";
      case 6:          return "> >";
      case 7:          return ">o<";
      case 8: case 9:  return "\\o/";
      case 10:         return "^_^";
      case 20:         return "x_x";
    }
  }
  else if (routine == 'X') return (rstep >= 8) ? "^_^" : "\\o/";
  else if (routine == 'C') return (rstep == 1) ? "O O" : "-_-";
  return "";
}

void updateLcd() {
  if (millis() - lastLcd < LCD_INTERVAL) return;
  lastLcd = millis();

  lcd.setCursor(0, 0);
  if (routine) { lcd.print(routineName()); lcd.print(" "); lcd.print(routineFace()); }
  else if (blocked) lcd.print("BLOCKED");
  else if (move)    lcd.print(moveName(move));
  else              lcd.print(stateName(cmd));
  lcd.print("            ");

  lcd.setCursor(0, 1);
  if (routine == 'Y' && rstep <= 3) {
    lcd.print("SCAN "); lcd.print(scanIdx); lcd.print("/8        ");
  }
  else if (routine == 'Y' && rstep >= 4) {
    lcd.print("gap s"); lcd.print(bestGap);
    lcd.print(" min"); lcd.print(sectorMin()); lcd.print("   ");
  }
  else {
    lcd.print("S"); lcd.print(carSpeed); lcd.print("  ");
    if (distanceCm >= 999) lcd.print("--- cm   ");
    else { lcd.print(distanceCm); lcd.print(" cm    "); }
  }
}