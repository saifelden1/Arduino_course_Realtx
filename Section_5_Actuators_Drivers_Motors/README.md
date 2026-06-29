# Section 5: Working with Actuators, Drivers and Motors

In this session, we study motor drive electronics. We explore how to control Servo motors and address current/power safety considerations when working with high-current inductive loads.

## Key Concepts Covered
- **Current Limits**: Arduino pins can safely source/sink only up to 20-40mA.
- **Inductive Loads**: Motors, servos, and solenoids draw heavy currents and require external drivers to prevent damaging microcontrollers.
- **H-Bridge Basics**: A circuit layout allowing voltage polarity reversal to control motor direction.
- **Separation of Power Rails**: Powering microcontroller logic from one source and heavy motor loads from another.
- **Shared Common Ground**: The vital requirement to connect the ground of all separate power supplies together so signals have a relative reference.
- **Servo Motor Control**: Position-based actuators controlled via duty cycles (1ms to 2ms pulses mapped to 0 to 180 degrees angle).
- **Servo Library**: Using the built-in Arduino `<Servo.h>` class to handle pulses.

## Hands-on Project: Controlling a Servo Motor via Potentiometer
We write a sketch to control a 9G Servo motor using a potentiometer. By turning the potentiometer, we map the analog position to an exact motor rotation angle between 0 and 180 degrees.

### Components Needed
- Arduino Board & Breadboard
- 1x SG90 Micro Servo Motor (9G)
- 1x Potentiometer (10k)
- 1x External 5V Power Source (optional, but recommended for heavy servo loads)
- Jumper Wires

### Wiring Diagram
| Component | Servo Pin | Arduino Pin / External Power | Notes |
| --- | --- | --- | --- |
| SG90 Servo | Orange / Yellow | Digital Pin 9 | PWM Servo control pin |
| SG90 Servo | Red (VCC) | External 5V (+) or Arduino 5V | Power pin (uses external for high loads) |
| SG90 Servo | Brown / Black | GND (Shared) | Must connect to external (-) and Arduino GND! |
| Potentiometer | Left Pin | GND | Ground |
| Potentiometer | Middle | A0 | Wiper analog voltage read |
| Potentiometer | Right Pin | 5V | 5V reference |

```
  [SG90 Servo Motor]
  Orange (Signal) --------- Pin 9
  Red (Power VCC) --------- Arduino 5V (or External +5V supply)
  Brown/Black (GND) ------- Arduino GND (Must connect to External GND if external power used!)

  [Potentiometer]
  Left (GND) -------------- GND
  Middle (Wiper) ---------- A0
  Right (5V) -------------- 5V
```

## How to Run the Code
1. Open the [ServoPotControl.ino](ServoPotControl/ServoPotControl.ino) file inside the `ServoPotControl` folder.
2. Upload the sketch to your board.
3. Turn the potentiometer knob: the servo motor arm will track the rotation angle dynamically.
4. Watch the Serial Monitor to observe potentiometer values and mapped servo positions.
