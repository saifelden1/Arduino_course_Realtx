/*
  Robot Car Graduation Project
  Integrates motor driving (L298N), wireless control (HC-05 BT),
  and status reporting (I2C LCD) into a unified system.
  
  Controls:
    'F'/'f' -> Forward
    'B'/'b' -> Backward
    'L'/'l' -> Left Turn
    'R'/'r' -> Right Turn
    'S'/'s' -> Stop
    '+'     -> Increase speed by 25
    '-'     -> Decrease speed by 25
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// 1. Pin Definitions for L298N Driver
const int pinENA = 5;  // PWM Left motor speed
const int pinIN1 = 7;  // Left motor dir 1
const int pinIN2 = 8;  // Left motor dir 2
const int pinIN3 = 4;  // Right motor dir 1
const int pinIN4 = 10; // Right motor dir 2
const int pinENB = 6;  // PWM Right motor speed

// 2. Pin Definitions for Bluetooth
const int pinBTRX = 2; // Connect to HC-05 TXD
const int pinBTTX = 3; // Connect to HC-05 RXD (via level divider)

// 3. Object Instances
SoftwareSerial btSerial(pinBTRX, pinBTTX);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// 4. Global Variables
int motorSpeed = 150; // Speed PWM duty cycle (0-255)
char currentCommand = 'S';
const char* motionStateStr = "STOPPED";

void setup() {
  // Set motor control pins as outputs
  pinMode(pinENA, OUTPUT);
  pinMode(pinIN1, OUTPUT);
  pinMode(pinIN2, OUTPUT);
  pinMode(pinIN3, OUTPUT);
  pinMode(pinIN4, OUTPUT);
  pinMode(pinENB, OUTPUT);
  
  stopMotors(); // Ensure motors are stopped on start

  Serial.begin(9600);
  btSerial.begin(9600);
  
  // Initialize LCD Screen
  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("Robot Car Init");
  lcd.setCursor(0, 1);
  lcd.print("Waiting for BT...");
  delay(1500);
  lcd.clear();
  
  updateDisplay();
}

void loop() {
  // Listen for commands from Bluetooth terminal
  if (btSerial.available() > 0) {
    char cmd = btSerial.read();
    handleCommand(cmd);
  }
}

// Function to parse inputs and execute motor/display states
void handleCommand(char cmd) {
  if (cmd == '\r' || cmd == '\n') return; // Ignore control chars
  
  Serial.print("Received Command: ");
  Serial.println(cmd);

  switch (cmd) {
    case 'F': case 'f':
      moveForward();
      motionStateStr = "FORWARD";
      currentCommand = 'F';
      break;
      
    case 'B': case 'b':
      moveBackward();
      motionStateStr = "BACKWARD";
      currentCommand = 'B';
      break;
      
    case 'L': case 'l':
      turnLeft();
      motionStateStr = "LEFT";
      currentCommand = 'L';
      break;
      
    case 'R': case 'r':
      turnRight();
      motionStateStr = "RIGHT";
      currentCommand = 'R';
      break;
      
    case 'S': case 's':
      stopMotors();
      motionStateStr = "STOPPED";
      currentCommand = 'S';
      break;
      
    case '+':
      motorSpeed = constrain(motorSpeed + 25, 60, 255);
      applyActiveSpeed();
      btSerial.print("INFO: Speed set to ");
      btSerial.println(motorSpeed);
      break;
      
    case '-':
      motorSpeed = constrain(motorSpeed - 25, 60, 255);
      applyActiveSpeed();
      btSerial.print("INFO: Speed set to ");
      btSerial.println(motorSpeed);
      break;
      
    default:
      btSerial.println("WARN: Invalid key. Use F, B, L, R, S, +, -");
      return; // Do not update display on invalid input
  }
  
  updateDisplay();
}

void moveForward() {
  // Left Motor Forward
  digitalWrite(pinIN1, HIGH);
  digitalWrite(pinIN2, LOW);
  analogWrite(pinENA, motorSpeed);
  
  // Right Motor Forward
  digitalWrite(pinIN3, HIGH);
  digitalWrite(pinIN4, LOW);
  analogWrite(pinENB, motorSpeed);
}

void moveBackward() {
  // Left Motor Backward
  digitalWrite(pinIN1, LOW);
  digitalWrite(pinIN2, HIGH);
  analogWrite(pinENA, motorSpeed);
  
  // Right Motor Backward
  digitalWrite(pinIN3, LOW);
  digitalWrite(pinIN4, HIGH);
  analogWrite(pinENB, motorSpeed);
}

void turnLeft() {
  // Spin Left: Left motor back, Right motor forward
  digitalWrite(pinIN1, LOW);
  digitalWrite(pinIN2, HIGH);
  analogWrite(pinENA, motorSpeed);
  
  digitalWrite(pinIN3, HIGH);
  digitalWrite(pinIN4, LOW);
  analogWrite(pinENB, motorSpeed);
}

void turnRight() {
  // Spin Right: Left motor forward, Right motor back
  digitalWrite(pinIN1, HIGH);
  digitalWrite(pinIN2, LOW);
  analogWrite(pinENA, motorSpeed);
  
  digitalWrite(pinIN3, LOW);
  digitalWrite(pinIN4, HIGH);
  analogWrite(pinENB, motorSpeed);
}

void stopMotors() {
  digitalWrite(pinIN1, LOW);
  digitalWrite(pinIN2, LOW);
  analogWrite(pinENA, 0);
  
  digitalWrite(pinIN3, LOW);
  digitalWrite(pinIN4, LOW);
  analogWrite(pinENB, 0);
}

// Adjust motor speed on the fly if robot is already moving
void applyActiveSpeed() {
  if (currentCommand != 'S') {
    analogWrite(pinENA, motorSpeed);
    analogWrite(pinENB, motorSpeed);
  }
}

// Draw state on 1602 LCD screen
void updateDisplay() {
  lcd.clear();
  // Row 0
  lcd.setCursor(0, 0);
  lcd.print("State: ");
  lcd.print(motionStateStr);
  
  // Row 1
  lcd.setCursor(0, 1);
  lcd.print("Speed PWM: ");
  lcd.print(motorSpeed);
}
