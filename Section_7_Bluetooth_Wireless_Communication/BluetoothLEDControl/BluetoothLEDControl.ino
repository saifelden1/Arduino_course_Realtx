/*
  Bluetooth LED Control
  Uses SoftwareSerial on Pin 2 (RX) and Pin 3 (TX) to communicate
  wirelessly with an HC-05/HC-06 Bluetooth module. Leaves hardware serial
  (pins 0/1) free for USB code uploads and serial monitor debugging.
  
  Baud rate: 9600
  Commands received wirelessly:
    '1' -> Turn Pin 13 LED ON
    '0' -> Turn Pin 13 LED OFF
    's' -> Return status message to smartphone
*/

#include <SoftwareSerial.h>

// Define Software Serial port: pin 2 is RX (goes to BT TX), pin 3 is TX (goes to BT RX)
SoftwareSerial btSerial(2, 3);

const int ledPin = 13; // Using onboard LED

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  // Set up hardware serial port for PC debugging
  Serial.begin(9600);
  Serial.println("PC Hardware Serial Initialized.");
  
  // Set up software serial port for Bluetooth communication
  btSerial.begin(9600); // Default baud rate of HC-05 is 9600
  btSerial.println("STATUS: Bluetooth receiver module active.");
}

void loop() {
  // 1. Listen for wireless commands from the phone
  if (btSerial.available() > 0) {
    char command = btSerial.read();
    Serial.print("BT Rx command: ");
    Serial.println(command);
    
    // Command switching logic
    if (command == '1') {
      digitalWrite(ledPin, HIGH);
      btSerial.println("ACK: LED turned ON");
    }
    else if (command == '0') {
      digitalWrite(ledPin, LOW);
      btSerial.println("ACK: LED turned OFF");
    }
    else if (command == 's' || command == 'S') {
      int currentVal = digitalRead(ledPin);
      btSerial.print("STATUS REPORT: LED is ");
      btSerial.println(currentVal ? "ON" : "OFF");
    }
    else if (command != '\n' && command != '\r') {
      btSerial.println("ERROR: Command unrecognized! Send '1', '0', or 's'.");
    }
  }

  // 2. Loopback: Send input typed in the PC Serial Monitor to the Bluetooth device (optional)
  if (Serial.available() > 0) {
    char pcInput = Serial.read();
    btSerial.write(pcInput);
  }
}
