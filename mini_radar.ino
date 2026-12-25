#include <Servo.h>
#include <LiquidCrystal.h>

const int TRIG = 9;
const int ECHO = 10;
Servo radar;
LiquidCrystal lcd(7, 8, 5, 4, 3, 2);

int nearCm = 0;      // closest object this sweep
int nearAngle = 0;

int readCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 30000);
  return t * 0.0343 / 2;
}

void showLine(int row, const char* label, int angle, int cm) {
  char text[17];
  snprintf(text, sizeof(text), "%s %3d: %3d cm ", label, angle, cm);
  lcd.setCursor(0, row);
  lcd.print(text);
}

void scanAt(int angle) {
  radar.write(angle);
  delay(40);
  int cm = readCm();

  if (cm > 0 && (nearCm == 0 || cm < nearCm)) {
    nearCm = cm;
    nearAngle = angle;
  }

  showLine(0, "Now", angle, cm);
  Serial.print(angle);
  Serial.print(",");
  Serial.println(cm);
}

void endSweep() {
  showLine(1, "Hit", nearAngle, nearCm);
  nearCm = 0;
  nearAngle = 0;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  radar.attach(11);
  lcd.begin(16, 2);
}

void loop() {
  for (int a = 15; a <= 165; a += 2) scanAt(a);
  endSweep();
  for (int a = 165; a >= 15; a -= 2) scanAt(a);
  endSweep();
}