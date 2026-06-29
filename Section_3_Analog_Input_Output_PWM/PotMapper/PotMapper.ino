/*
  PotMapper
  Reads analog potentiometer voltages (0-1023), maps it, and controls:
    1. LED brightness (PWM 0-255 on Pin 9)
    2. Piezo buzzer frequency (tone() 100Hz - 2000Hz on Pin 8)
  Also reads room illumination using an LDR divider on A1.
*/

const int potPin = A0;      // Potentiometer wiper on A0
const int ldrPin = A1;      // LDR divider output on A1
const int buzzerPin = 8;    // Buzzer driven on digital Pin 8
const int ledPin = 9;       // LED on PWM Pin 9

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Analog IO and PWM System Ready.");
}

void loop() {
  // 1. Read Potentiometer (ADC value between 0 and 1023)
  int potValue = analogRead(potPin);
  
  // 2. Read LDR value (ADC value between 0 and 1023)
  int ldrValue = analogRead(ldrPin);

  // 3. Map Pot value (0-1023) to LED brightness (0-255)
  int ledBrightness = map(potValue, 0, 1023, 0, 255);
  analogWrite(ledPin, ledBrightness);

  // 4. Map Pot value to Tone Frequency (100Hz to 2000Hz)
  // If the potentiometer is dialed all the way down, turn tone off completely.
  if (potValue < 15) {
    noTone(buzzerPin);
  } else {
    int pitch = map(potValue, 15, 1023, 100, 2000);
    tone(buzzerPin, pitch);
  }

  // 5. Non-blocking debug printing to Serial Monitor every 250ms
  static unsigned long lastLog = 0;
  if (millis() - lastLog >= 250) {
    lastLog = millis();
    Serial.print("Potentiometer ADC: "); Serial.print(potValue);
    Serial.print(" | LED Duty: "); Serial.print(ledBrightness);
    Serial.print(" | LDR ADC: "); Serial.print(ldrValue);
    
    // Simple light diagnostic
    if (ldrValue > 700) {
      Serial.println(" [Status: Bright]");
    } else if (ldrValue > 300) {
      Serial.println(" [Status: Dim]");
    } else {
      Serial.println(" [Status: Dark]");
    }
  }

  delay(15); // Short pause to stabilize ADC conversions
}
