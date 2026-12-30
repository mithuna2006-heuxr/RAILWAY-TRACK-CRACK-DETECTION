/*
  Project: Rail Crack Detection Robot
  Controller: Arduino Nano (ATmega328P)
  Motor driver: L298N
  Sensor: Digital IR obstacle/reflective sensor module
  Display: 16x2 I2C LCD
  Alarm: Active buzzer

  IMPORTANT:
  - This is a practical starter sketch based on the reference schematic.
  - Verify the actual board, sensor type, motor driver and wiring before powering.
  - Set CRACK_ACTIVE_STATE to LOW or HIGH after testing your sensor.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Common I2C addresses are 0x27 and 0x3F.
// If the LCD stays blank, check the backpack address.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// IR sensor digital output
const byte IR_SENSOR_PIN = 2;

// Active buzzer
const byte BUZZER_PIN = 3;

// L298N motor driver pins
const byte ENA = 9;   // Left motor pair speed (PWM)
const byte IN1 = 5;
const byte IN2 = 6;

const byte ENB = 10;  // Right motor pair speed (PWM)
const byte IN3 = 7;
const byte IN4 = 8;

// Change this to HIGH if your sensor output becomes HIGH
// when the crack/gap is detected.
const byte CRACK_ACTIVE_STATE = LOW;

const byte MOTOR_SPEED = 150; // 0 to 255; adjust for your robot

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void showNormalStatus() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RAIL MONITORING");
  lcd.setCursor(0, 1);
  lcd.print("Track: NORMAL");
}

void showCrackStatus() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RAIL CRACK");
  lcd.setCursor(0, 1);
  lcd.print("DETECTED! STOP");
}

void setup() {
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  stopMotors();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("RAIL CRACK");
  lcd.setCursor(0, 1);
  lcd.print("DETECTOR ROBOT");
  delay(1500);
  showNormalStatus();
}

void loop() {
  const int sensorValue = digitalRead(IR_SENSOR_PIN);

  if (sensorValue == CRACK_ACTIVE_STATE) {
    // Stop the robot immediately when the sensor indicates a crack.
    stopMotors();
    digitalWrite(BUZZER_PIN, HIGH);
    showCrackStatus();

    // Keep the robot stopped until the sensor no longer reports a crack.
    while (digitalRead(IR_SENSOR_PIN) == CRACK_ACTIVE_STATE) {
      stopMotors();
      digitalWrite(BUZZER_PIN, HIGH);
      delay(50);
    }

    digitalWrite(BUZZER_PIN, LOW);
    showNormalStatus();
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    showNormalStatus();
    moveForward();
  }

  delay(50);
}
