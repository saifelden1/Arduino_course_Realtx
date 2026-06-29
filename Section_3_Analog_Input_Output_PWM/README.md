# Section 3: Analog (INPUT - OUTPUT) & PWM

This session explains Analog signals. You will learn about Analog-to-Digital Conversion (ADC) to read sensors and Pulse Width Modulation (PWM) to output simulated analog values.

## Key Concepts Covered
- **ADC (Analog-to-Digital Converter)**: Transforming continuous voltage (0V-5V) to digital numbers (0-1023) using a 10-bit converter.
- **Voltage Dividers**: Utilizing series resistors to output proportional middle voltages.
- **Potentiometers**: A three-terminal variable resistor functioning as an adjustable voltage divider.
- **LDR (Light Dependent Resistor)**: Light sensor whose resistance decreases as light levels increase.
- **Piezo Buzzer**: Direct frequency actuator that makes sounds via mechanical vibration.
- **PWM (Pulse Width Modulation)**: Simulating analog voltages by switching digital output pins rapidly (duty cycle between 0% and 100% via `analogWrite()`).
- **Data Mapping**: Scaling ranges of variables (e.g., converting 0-1023 sensor inputs to 0-255 PWM outputs).

## Hands-on Project: Reading Potentiometer & Mapping Output
We build a system where reading a Potentiometer maps to LED brightness (via PWM) and maps to a Buzzer's tone frequency (via `tone()`). Simultaneously, we monitor ambient room light levels using an LDR divider.

### Components Needed
- Arduino Board, Breadboard, Jumper wires
- 1x Potentiometer (e.g., 10k)
- 1x LDR (Photoresistor)
- 1x Piezo Buzzer (Passive)
- 1x LED & 1x 220-ohm Resistor
- 1x 10k-ohm Resistor (for LDR divider)

### Wiring Diagram
| Component | Device Pin | Arduino Pin | Notes |
| --- | --- | --- | --- |
| Potentiometer | Left Pin | GND | Ground reference |
| Potentiometer | Middle (Wiper)| A0 | Analog input pin |
| Potentiometer | Right Pin | 5V | 5V reference |
| LDR | Pin 1 | 5V | Light sensor leg 1 |
| LDR | Pin 2 | A1 / Resistor | Junction point for Analog Read A1 |
| 10k Resistor | Pin 1 | A1 / LDR | Pull-down resistor junction |
| 10k Resistor | Pin 2 | GND | Connects pull-down resistor to GND |
| Piezo Buzzer | Positive (+) | Digital Pin 8 | Sound tone drive pin |
| Piezo Buzzer | Negative (-) | GND | Ground connection |
| LED | Anode (+) | Digital Pin 9 | PWM output pin (via 220-ohm resistor) |
| LED | Cathode (-) | GND | Ground connection |

```
  [Potentiometer]
  GND (Left) -------- GND
  Wiper (Middle) ---- A0
  5V (Right) -------- 5V

  [LDR Voltage Divider]
  5V ----------- [ LDR ] ------ A1 ------ [ 10k Resistor ] ------ GND

  [Buzzer]
  Pin 8 -------- [ + Buzzer - ] -------- GND

  [LED]
  Pin 9 (PWM) -- [ 220R Resistor ] ----- [ LED ] --------------- GND
```

## How to Run the Code
1. Open the [PotMapper.ino](PotMapper/PotMapper.ino) file inside the `PotMapper` folder.
2. Upload the code to your Arduino.
3. Turn the potentiometer shaft: the LED brightness will change, and the buzzer will squeal with varying pitch.
4. Block light to the LDR with your finger, and watch raw values change in the Serial Monitor (9600 Baud).
