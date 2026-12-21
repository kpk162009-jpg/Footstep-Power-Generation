/*
 * Footstep Power Generation System (Arduino UNO)
 *
 * Pin Connections:
 * - A0      : Voltage divider midpoint (100k / 10k) after bridge rectifier & 10uF capacitor
 * - D8      : BC547 transistor base (via 10k resistor) for LED strip indicator
 * - A4      : I2C LCD SDA
 * - A5      : I2C LCD SCL
 * - 5V/GND  : I2C LCD VCC & GND
 * - Vin/GND : 2 x 18650 battery pack (+/-)
 *
 * Required Library:
 * - LiquidCrystal I2C by Frank de Brabander
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Step counter and LED timing variables
int prev = 0;
int stepCount = 0;
unsigned long previousMillis = 0;
const long interval = 100;
unsigned long currentMillis;

// Voltage calculation variables
float v, vout, vin;

// Initialize 16x2 I2C LCD at address 0x27 (change to 0x3F if screen stays blank)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  pinMode(8, OUTPUT); // LED strip indicator via BC547 transistor

  // Initialize the LCD
  lcd.init();
  lcd.backlight();

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("FOOT STEP POWER");
  lcd.setCursor(0, 1);
  lcd.print("   GENERATOR");
  delay(2000);

  // Main screen labels
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("STEP COUNT:");
  lcd.setCursor(0, 1);
  lcd.print("VOLTAGE:");
}

void loop() {
  v = analogRead(A0);
  currentMillis = millis();

  // Count a new step on transition from 0 to a positive reading
  if (v != 0 && prev == 0) {
    stepCount += 1;
    digitalWrite(8, HIGH); // Turn ON LED strip
    lcd.setCursor(12, 0);
    lcd.print(stepCount);
  } else {
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      digitalWrite(8, LOW); // Turn OFF LED strip
    }
  }

  prev = v;

  // Calculate and display generated voltage in mV
  lcd.setCursor(9, 1);
  vout = (v * 5.00) / 1024.00;
  vin = (vout / 0.040909) * 100.0;
  lcd.print(vin);
  lcd.print("mV   ");

  delay(200);
}
