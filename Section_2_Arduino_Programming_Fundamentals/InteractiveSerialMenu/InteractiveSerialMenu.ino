/*
  Interactive Serial Menu
  Demonstrates Arduino programming fundamentals: variables, control flow,
  non-blocking timing, and Serial debugging.
  
  Commands available in Serial Monitor (9600 baud):
  '1' - Turn LED ON (static)
  '0' - Turn LED OFF (static)
  'b' - Toggle LED Blinking mode
  '+' - Make blinking faster (decrease interval by 50ms)
  '-' - Make blinking slower (increase interval by 50ms)
  's' - Print current system status
*/

const int ledPin = 9;       // Pin connected to the LED
bool ledState = false;      // Track LED ON/OFF state
bool isBlinking = false;    // Track if LED is currently blinking
unsigned long blinkInterval = 500; // Blink rate in ms
unsigned long lastBlinkTime = 0;   // Timestamp of last blink transition

void setup() {
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.begin(9600);
  delay(500); // Give serial monitor time to settle
  printMenu();
}

void loop() {
  // 1. Process serial commands if available
  if (Serial.available() > 0) {
    char command = Serial.read();
    handleCommand(command);
  }

  // 2. Perform blinking logic if blinking mode is enabled
  if (isBlinking) {
    unsigned long currentMillis = millis();
    if (currentMillis - lastBlinkTime >= blinkInterval) {
      lastBlinkTime = currentMillis;
      ledState = !ledState;
      digitalWrite(ledPin, ledState ? HIGH : LOW);
    }
  }
}

// Print commands list to the console
void printMenu() {
  Serial.println("\n=== Interactive Serial Menu ===");
  Serial.println("Commands:");
  Serial.println("  1 -> Turn LED ON");
  Serial.println("  0 -> Turn LED OFF");
  Serial.println("  b -> Toggle Blinking Mode");
  Serial.println("  + -> Blink Faster (+speed, -50ms interval)");
  Serial.println("  - -> Blink Slower (-speed, +50ms interval)");
  Serial.println("  s -> Show Current LED Settings");
  Serial.println("================================\n");
}

// Command interpreter logic
void handleCommand(char cmd) {
  // Filter out control characters (newlines/carriage returns)
  if (cmd == '\n' || cmd == '\r') return;
  
  switch (cmd) {
    case '1':
      isBlinking = false;
      ledState = true;
      digitalWrite(ledPin, HIGH);
      Serial.println("Command: LED Static ON");
      break;
      
    case '0':
      isBlinking = false;
      ledState = false;
      digitalWrite(ledPin, LOW);
      Serial.println("Command: LED Static OFF");
      break;
      
    case 'b':
      isBlinking = !isBlinking;
      Serial.print("Command: Blinking Mode: ");
      Serial.println(isBlinking ? "ENABLED" : "DISABLED");
      break;
      
    case '+':
      if (blinkInterval > 50) {
        blinkInterval -= 50;
        Serial.print("Command: Blink Speed Up. Interval: ");
        Serial.print(blinkInterval);
        Serial.println(" ms");
      } else {
        Serial.println("Speed is at maximum (50ms interval)!");
      }
      break;
      
    case '-':
      blinkInterval += 50;
      Serial.print("Command: Blink Speed Down. Interval: ");
      Serial.print(blinkInterval);
      Serial.println(" ms");
      break;
      
    case 's':
      Serial.println("\n----- SYSTEM CONFIGURATION -----");
      Serial.print("LED Pin: "); Serial.println(ledPin);
      Serial.print("Static LED State: "); Serial.println(ledState ? "HIGH/ON" : "LOW/OFF");
      Serial.print("Blink State: "); Serial.println(isBlinking ? "ACTIVE" : "INACTIVE");
      Serial.print("Blink Interval: "); Serial.print(blinkInterval); Serial.println(" ms");
      Serial.println("--------------------------------\n");
      break;
      
    default:
      Serial.print("Error: Unknown command '");
      Serial.print(cmd);
      Serial.println("'. Type 's' to view menu options.");
      break;
  }
}
