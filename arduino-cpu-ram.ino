#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 6);

const int cpuPin = 13;
const int ramPin = 12;

void setup() {
  pinMode(cpuPin, OUTPUT);
  pinMode(ramPin, OUTPUT);

  digitalWrite(cpuPin, LOW);
  digitalWrite(ramPin, LOW);

  Serial.begin(115200);

  lcd.begin(16, 2);
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("CPU:0% RAM:0%");

  lcd.setCursor(0, 1);
  lcd.print("UP:0M DN:0M");
}

void loop() {
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');

    int p1 = data.indexOf(',');
    int p2 = data.indexOf(',', p1 + 1);
    int p3 = data.indexOf(',', p2 + 1);

    if (p1 != -1 && p2 != -1 && p3 != -1) {
      float cpu = data.substring(0, p1).toFloat();
      float ram = data.substring(p1 + 1, p2).toFloat();
      float upload = data.substring(p2 + 1, p3).toFloat();
      float download = data.substring(p3 + 1).toFloat();

      lcd.setCursor(0, 0);
      lcd.print("CPU:");
      lcd.print(cpu, 0);
      lcd.print("% RAM:");
      lcd.print(ram, 0);
      lcd.print("% ");

      lcd.setCursor(0, 1);
      lcd.print("UP:");
      lcd.print(upload, 1);
      lcd.print("M DN:");
      lcd.print(download, 1);
      lcd.print("M   ");

      if (cpu >= 80.0) {
        digitalWrite(cpuPin, HIGH);
      } else {
        digitalWrite(cpuPin, LOW);
      }

      if (ram >= 80.0) {
        digitalWrite(ramPin, HIGH);
      } else {
        digitalWrite(ramPin, LOW);
      }
    }
  }
}