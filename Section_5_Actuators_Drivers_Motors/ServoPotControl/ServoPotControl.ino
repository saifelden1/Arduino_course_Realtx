/*
  ServoPotControl
  Reads the analog position of a potentiometer (A0) and maps it
  to position a SG90 Servo motor (0 to 180 degrees) on Pin 9.
  Demonstrates motor actuation and current limits management.
*/

#include <Servo.h>

Servo myServo;             // Create a Servo object
const int potPin = A0;     // Potentiometer wiper pin
const int servoPin = 9;    // Servo PWM control pin
int lastAngle = -1;        // Tracking variable to filter noise and jitter

void setup() {
  myServo.attach(servoPin); // Bind servo object to Pin 9
  Serial.begin(9600);
  Serial.println("Servo Potentiometer Actuator Controller Ready.");
}

void loop() {
  // 1. Read Potentiometer analog input value (0 to 1023)
  int potValue = analogRead(potPin);
  
  // 2. Map input (0-1023) to Servo angle (0 to 180 degrees)
  int angle = map(potValue, 0, 1023, 0, 180);
  
  // 3. Write command only if angle changes by more than 1 degree.
  // This filters out analog noise read jitter on A0.
  if (abs(angle - lastAngle) > 1) {
    myServo.write(angle);
    lastAngle = angle;
    
    // Log target state to the serial console
    Serial.print("Sensor Read: ");
    Serial.print(potValue);
    Serial.print(" -> Mapped Angle: ");
    Serial.print(angle);
    Serial.println(" degrees");
  }
  
  delay(15); // Small delay to let the servo physically travel to position
}
