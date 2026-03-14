#include <Wire.h>
#include "RTClib.h"
#include <LiquidCrystal.h>
#include <Servo.h>

RTC_DS3231 rtc;
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);
Servo servoMotor;

const int relayPin = 10;
const int servoPin = 9;
const int ledPin   = 12;

bool deviceOn = false;

// Default ON/OFF schedule
int onYear = 2025, onMonth = 10, onDay = 19, onHour = 20, onMinute = 30, onSecond = 0;
int offYear = 2025, offMonth = 10, offDay = 20, offHour = 12, offMinute = 31, offSecond = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  servoMotor.attach(servoPin);
  pinMode(relayPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(relayPin, LOW);
  digitalWrite(ledPin, LOW);
  servoMotor.write(0);

  if (!rtc.begin()) {
    lcd.print("RTC not found!");
    while (1);
  }

  lcd.print("Appliance Timer");
  delay(1000);
  lcd.clear();

  Serial.println("=== Appliance Timer System ===");
  Serial.println("To set ON time:  ON yyyy mm dd hh mm ss");
  Serial.println("To set OFF time: OFF yyyy mm dd hh mm ss");
  Serial.println("Example: ON 2025 10 19 20 30 00");
  Serial.println("Example: OFF 2025 10 20 12 31 00");
  Serial.println("----------------------------------");
}

void setDevice(bool on) {
  digitalWrite(relayPin, on);
  digitalWrite(ledPin, on);
  servoMotor.write(on ? 90 : 0);
  deviceOn = on;
}
void printTimeLine(DateTime now) {
  Serial.print("Time: ");
  Serial.print(now.year()); Serial.print('/');
  if (now.month()<10) Serial.print('0'); Serial.print(now.month()); Serial.print('/');
  if (now.day()<10) Serial.print('0'); Serial.print(now.day()); Serial.print(' ');
  if (now.hour()<10) Serial.print('0'); Serial.print(now.hour()); Serial.print(':');
  if (now.minute()<10) Serial.print('0'); Serial.print(now.minute()); Serial.print(':');
  if (now.second()<10) Serial.print('0'); Serial.print(now.second());

  Serial.print(" | State: "); Serial.print(deviceOn ? "ON" : "OFF");

  Serial.print(" | ON-> "); 
  Serial.print(onYear); Serial.print('/'); Serial.print(onMonth); Serial.print('/'); Serial.print(onDay); Serial.print(' ');
  Serial.print(onHour); Serial.print(':'); Serial.print(onMinute); Serial.print(':'); Serial.print(onSecond);

  Serial.print(" | OFF-> "); 
  Serial.print(offYear); Serial.print('/'); Serial.print(offMonth); Serial.print('/'); Serial.print(offDay); Serial.print(' ');
  Serial.print(offHour); Serial.print(':'); Serial.print(offMinute); Serial.print(':'); Serial.println(offSecond);
}

void handleSerialInput() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.startsWith("ON")) {
      sscanf(input.c_str(), "ON %d %d %d %d %d %d",
             &onYear, &onMonth, &onDay, &onHour, &onMinute, &onSecond);
      Serial.println("✅ ON time updated!");
    }
    else if (input.startsWith("OFF")) {
      sscanf(input.c_str(), "OFF %d %d %d %d %d %d",
             &offYear, &offMonth, &offDay, &offHour, &offMinute, &offSecond);
      Serial.println("✅ OFF time updated!");
    }
    else {
      Serial.println("⚠️ Invalid command. Use:");
      Serial.println("ON yyyy mm dd hh mm ss");
      Serial.println("OFF yyyy mm dd hh mm ss");
    }
  }
  
  // rtc.adjust(DateTime(2025, 8, 23, 14, 25, 0));
}

void loop() {
  handleSerialInput();  // check for serial input continuously

  DateTime now = rtc.now();

  DateTime onTime(onYear, onMonth, onDay, onHour, onMinute, onSecond);
  DateTime offTime(offYear, offMonth, offDay, offHour, offMinute, offSecond);

  if (now >= onTime && now < offTime && !deviceOn) setDevice(true);
  else if ((now < onTime || now >= offTime) && deviceOn) setDevice(false);
  // LCD display
  lcd.setCursor(0, 0);
  lcd.print(now.year()); lcd.print('/');
  if (now.month()<10) lcd.print('0'); lcd.print(now.month()); lcd.print('/');
  if (now.day()<10) lcd.print('0'); lcd.print(now.day());
  lcd.setCursor(0, 1);
  if (now.hour()<10) lcd.print('0'); lcd.print(now.hour()); lcd.print(':');
  if (now.minute()<10) lcd.print('0'); lcd.print(now.minute()); lcd.print(':');
  if (now.second()<10) lcd.print('0'); lcd.print(now.second());
  lcd.print(' ');
  lcd.print(deviceOn ? "ON " : "OFF");
  printTimeLine(now);
  delay(1000);
}
