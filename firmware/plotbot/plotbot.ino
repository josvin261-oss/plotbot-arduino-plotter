// Simple pen plotter for an Uno and CNC shield
// Serial Monitor: 9600 baud, Newline
// U = pen up, D = pen down, H = home, S = stop
// X 20 moves X to 20 mm. Y 30 moves Y to 30 mm.

#include <Servo.h>

int xStepPin = 2;
int yStepPin = 3;
int xDirPin = 5;
int yDirPin = 6;
int enablePin = 8;
int xSwitchPin = 9;
int ySwitchPin = 10;
int servoPin = 11;

int stepsPerMM = 80;
int maxX = 0; // measure the travel after backing off from home
int maxY = 0;
int penUpAngle = 90;
int penDownAngle = 40;
const int backoffMM = 2;
const bool xTowardHome = LOW; // flip this if X homes the wrong way
const bool yTowardHome = LOW;

Servo penServo;
long xPos = 0;
long yPos = 0;
bool homed = false;
bool skipLine = false;

void setup() {
  digitalWrite(enablePin, HIGH);
  pinMode(enablePin, OUTPUT);
  pinMode(xStepPin, OUTPUT);
  pinMode(yStepPin, OUTPUT);
  pinMode(xDirPin, OUTPUT);
  pinMode(yDirPin, OUTPUT);
  pinMode(xSwitchPin, INPUT_PULLUP);
  pinMode(ySwitchPin, INPUT_PULLUP);

  penServo.attach(servoPin);
  penUp();

  Serial.begin(9600);
  Serial.println("ready");
}

void loop() {
  if (Serial.available() == 0) return;

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  if (cmd == "S") {
    skipLine = false;
    stopMotors("motors off");
  } else if (skipLine) {
    skipLine = false;
    return;
  } else if (cmd == "U") {
    penUp();
    Serial.println("ok");
  } else if (cmd == "D") {
    penDown();
    Serial.println("ok");
  } else if (cmd == "H") {
    homeAxes();
  } else if (cmd.startsWith("X ") || cmd.startsWith("Y ")) {
    bool isX = cmd[0] == 'X';
    const char *number = cmd.c_str() + 2;
    char *end;
    long mm = strtol(number, &end, 10);
    if (end == number || *end != '\0') {
      Serial.println("use X 20 or Y 30");
    } else if (isX) {
      moveAxis(mm, maxX, xPos, xStepPin, xDirPin, xSwitchPin, xTowardHome);
    } else {
      moveAxis(mm, maxY, yPos, yStepPin, yDirPin, ySwitchPin, yTowardHome);
    }
  } else if (cmd.length() > 0) {
    Serial.println("what?");
  }
}

void penUp() {
  penServo.write(penUpAngle);
  delay(300);
}

void penDown() {
  penServo.write(penDownAngle);
  delay(300);
}

void stopMotors(const char *message) {
  digitalWrite(enablePin, HIGH);
  homed = false;
  penServo.write(penUpAngle);
  Serial.println(message);
}

bool stopWhileMoving() {
  while (Serial.available()) {
    char c = Serial.read();
    skipLine = c != '\n' && c != '\r';
    if (c == 'S') {
      stopMotors("motors off");
      return true;
    }
  }
  return false;
}

void oneStep(int stepPin) {
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(800);
  digitalWrite(stepPin, LOW);
  delayMicroseconds(800);
}

void moveAxis(long mm, int maxMM, long &pos, int stepPin, int dirPin, int sw, bool towardHome) {
  if (!homed) {
    Serial.println("home first");
    return;
  }
  if (mm < 0 || mm > maxMM) {
    Serial.println("out of range");
    return;
  }

  long target = mm * stepsPerMM;
  bool forward = target > pos;
  digitalWrite(dirPin, forward ? !towardHome : towardHome);

  while (pos != target) {
    if (stopWhileMoving()) return;
    if (!forward && digitalRead(sw) == LOW) {
      stopMotors("hit switch");
      return;
    }
    oneStep(stepPin);
    pos += forward ? 1 : -1;
  }
  Serial.println("ok");
}

bool backOff(int stepPin, int dirPin, int sw, bool towardHome) {
  digitalWrite(dirPin, !towardHome);
  for (long i = 0; i < (long)backoffMM * stepsPerMM; i++) {
    if (stopWhileMoving()) return false;
    oneStep(stepPin);
  }
  if (digitalRead(sw) == LOW) {
    stopMotors("switch stuck");
    return false;
  }
  return true;
}

bool homeAxis(int stepPin, int dirPin, int sw, bool towardHome, int maxMM) {
  if (digitalRead(sw) == LOW && !backOff(stepPin, dirPin, sw, towardHome)) return false;

  digitalWrite(dirPin, towardHome);
  long left = ((long)maxMM + backoffMM) * stepsPerMM;
  while (digitalRead(sw) == HIGH && left > 0) {
    if (stopWhileMoving()) return false;
    oneStep(stepPin);
    left--;
  }
  delay(5);
  if (digitalRead(sw) == HIGH) {
    stopMotors("switch not found");
    return false;
  }
  return backOff(stepPin, dirPin, sw, towardHome);
}

void homeAxes() {
  if (maxX <= backoffMM || maxY <= backoffMM) {
    Serial.println("set maxX and maxY first");
    return;
  }
  homed = false;
  penUp();
  if (stopWhileMoving()) return;
  digitalWrite(enablePin, LOW);

  if (!homeAxis(xStepPin, xDirPin, xSwitchPin, xTowardHome, maxX)) return;
  if (!homeAxis(yStepPin, yDirPin, ySwitchPin, yTowardHome, maxY)) return;

  xPos = 0;
  yPos = 0;
  homed = true;
  Serial.println("homed");
}
