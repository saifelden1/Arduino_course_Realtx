/*
  Ultrasonic Non-blocking Monitor
  Measures distance using the HC-SR04 sensor.
  Blinks an LED at a speed that increases as an object gets closer.
  Uses non-blocking timing (millis()) to blink the LED, demonstrating how
  to run multiple independent tasks concurrently without delay().
*/

const int trigPin = 11; // Sensor trigger pin
const int echoPin = 12; // Sensor echo pin
const int ledPin = 9;   // PWM LED warning light pin

unsigned long lastMeasureTime = 0;
const unsigned long measureInterval = 100; // Measure distance every 100ms

unsigned long lastLedBlinkTime = 0;
unsigned long ledBlinkInterval = 1000;     // Initial blink interval (slow)
bool ledState = false;

float distanceCm = 0.0;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("Ultrasonic Non-blocking Monitor Initialized.");
}

void loop() {
  unsigned long currentMillis = millis();

  // Task 1: Trigger ultrasonic measurements every 100ms
  if (currentMillis - lastMeasureTime >= measureInterval) {
    lastMeasureTime = currentMillis;
    distanceCm = getDistance();
    
    // Adjust LED blink rate interval based on target distance
    if (distanceCm < 10.0) {
      ledBlinkInterval = 80;    // Rapid warning blink
    } else if (distanceCm < 25.0) {
      ledBlinkInterval = 250;   // Medium speed blink
    } else if (distanceCm < 60.0) {
      ledBlinkInterval = 700;   // Slow blink
    } else {
      ledBlinkInterval = 0;     // LED OFF (Safe distance)
    }
    
    // Print distance to Serial Monitor
    Serial.print("Target Distance: ");
    Serial.print(distanceCm, 1);
    Serial.println(" cm");
  }

  // Task 2: Handle LED flashing based on calculated rate interval
  if (ledBlinkInterval > 0) {
    if (currentMillis - lastLedBlinkTime >= ledBlinkInterval) {
      lastLedBlinkTime = currentMillis;
      ledState = !ledState;
      digitalWrite(ledPin, ledState ? HIGH : LOW);
    }
  } else {
    // If distance is safe, keep LED off
    digitalWrite(ledPin, LOW);
  }
}

// Function to read raw sensor echo duration and compute distance in cm
float getDistance() {
  // Ensure trigger pin is low
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  
  // Send 10 microsecond HIGH pulse to trigger
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Measure the Echo pin HIGH pulse length (timeout at 30,000 microseconds)
  long duration = pulseIn(echoPin, HIGH, 30000); 
  
  if (duration == 0) {
    return 999.0; // Out of range or no obstacle detected
  }
  
  // Calculate distance: duration * speed of sound (340 m/s -> 0.0343 cm/us) / 2 (round-trip)
  return (duration * 0.0343) / 2.0;
}
