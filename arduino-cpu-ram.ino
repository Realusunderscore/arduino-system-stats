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
  lcd.print("CPU: 0.0%");

  lcd.setCursor(0, 1);
  lcd.print("RAM: 0.0%");
}

void loop() {
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');

    int separator = data.indexOf(',');

    if (separator != -1) {
      float cpu = data.substring(0, separator).toFloat();
      float ram = data.substring(separator + 1).toFloat();

      lcd.setCursor(0, 0);
      lcd.print("CPU:");
      lcd.print(cpu, 1);
      lcd.print("%       ");

      lcd.setCursor(0, 1);
      lcd.print("RAM:");
      lcd.print(ram, 1);
      lcd.print("%       ");

      if (cpu >= 1.0) {
        digitalWrite(cpuPin, HIGH);
      } else {
        digitalWrite(cpuPin, LOW);
      }

      if (ram >= 1.0) {
        digitalWrite(ramPin, HIGH);
      } else {
        digitalWrite(ramPin, LOW);
      }
    }
  }
}