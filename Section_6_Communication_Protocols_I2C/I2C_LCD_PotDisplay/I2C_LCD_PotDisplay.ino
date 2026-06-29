/*
  I2C LCD Potentiometer Display
  Reads potentiometer positions on Analog Pin A0 and prints status
  in real-time to a 16x2 character Liquid Crystal Display using I2C communication.
  
  Demonstrates pin-count compression (reducing 16 connections to 4 wires).
  Required Library: "LiquidCrystal I2C" by Frank de Brabander (in Library Manager).
*/

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Instantiate LCD module: address 0x27 (typical default), 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int potPin = A0;
int lastPotValue = -1;

void setup() {
  Serial.begin(9600);
  
  // Initialize LCD screen hardware
  lcd.init();
  lcd.backlight(); // Turn on backlight LED
  
  // Show startup splash message
  lcd.setCursor(0, 0); // Position: Column 0, Row 0
  lcd.print("I2C LCD Display");
  lcd.setCursor(0, 1); // Position: Column 0, Row 1
  lcd.print("Init Scanner...");
  delay(1500);
  lcd.clear();
}

void loop() {
  // 1. Read potentiometer sensor value
  int potValue = analogRead(potPin);
  
  // 2. Only write to LCD when value changes.
  // Constant screen redraws cause harsh backlight/text flickering.
  if (abs(potValue - lastPotValue) > 2) {
    lastPotValue = potValue;
    
    // Convert 10-bit raw ADC to voltage representation
    float voltage = potValue * (5.0 / 1023.0);
    
    // Print ADC result to line 1
    lcd.setCursor(0, 0);
    lcd.print("ADC Raw: ");
    lcd.print(potValue);
    lcd.print("    "); // Pad spaces to erase residual trailing character artifacts
    
    // Print voltage calculation to line 2
    lcd.setCursor(0, 1);
    lcd.print("Voltage: ");
    lcd.print(voltage, 2); // Print float with 2 decimal places
    lcd.print(" V  ");
    
    // Also output debug serial logging
    Serial.print("ADC: "); Serial.print(potValue);
    Serial.print(" -> Volts: "); Serial.println(voltage);
  }
  
  delay(50); // Loop pacing delay
}
