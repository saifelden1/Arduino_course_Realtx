# Section 8: Graduation Project (Robot Car)

This graduation project combines everything you've learned. We build a Mobile-Controlled RC Robot Car featuring an L298N motor driver, HC-05 Bluetooth module, and an I2C LCD screen to display vehicle states.

## Key Concepts Covered
- **System Integration**: Combining inputs (Bluetooth commands), logic (Arduino control), and outputs (DC motors, LCD feedback) into a single design.
- **L298N Dual H-Bridge Driver**: Controlling speed (using PWM inputs ENA/ENB) and rotation direction of DC motors.
- **Power Management**: Sourcing 7.4V-12V battery power directly to the motor driver while regulating power to the Arduino.
- **Shared Common Ground**: Essential connections to bridge battery, driver, and Arduino grounds.
- **State Machine Programming**: Organizing code into clean, deterministic motion states (Forward, Backward, Left, Right, Stop).
- **Concurrency & Non-blocking Design**: Designing the loop to handle Bluetooth inputs and update the LCD without introducing program lag.

## Graduation Project: Mobile-controlled Robot Car
We build a 2-wheel (or 4-wheel) robot car. It receives motion commands ('F', 'B', 'L', 'R', 'S', '+', '-') via Bluetooth, translates these commands into dual DC motor actions via the L298N driver, and displays the state and current speed on the LCD display.

### Components Needed
- Arduino Board
- Robot Car Chassis with 2x (or 4x) DC Motors
- L298N Dual H-Bridge Motor Driver Module
- HC-05 Bluetooth Module (with 1k & 2k resistors for level shifter)
- I2C 1602 LCD Screen
- External Battery Source (e.g., 2x 18650 Li-ion cells in series = 7.4V-8.4V)
- Jumper Wires & Breadboard

### Wiring Diagram
| Component/Module | Module Pin | Arduino Pin | Notes |
| --- | --- | --- | --- |
| L298N Driver | ENA (Speed Left) | Digital Pin 5 (PWM) | Remove jumper, connect to Pin 5 |
| L298N Driver | IN1 (Dir Left 1) | Digital Pin 7 | Control input 1 |
| L298N Driver | IN2 (Dir Left 2) | Digital Pin 8 | Control input 2 |
| L298N Driver | IN3 (Dir Right 1)| Digital Pin 4 | Control input 3 |
| L298N Driver | IN4 (Dir Right 2)| Digital Pin 10 | Control input 4 |
| L298N Driver | ENB (Speed Right)| Digital Pin 6 (PWM) | Remove jumper, connect to Pin 6 |
| L298N Driver | OUT1, OUT2 | Left Motor terminals | Motor Output |
| L298N Driver | OUT3, OUT4 | Right Motor terminals | Motor Output |
| L298N Driver | GND | GND (Shared) | Tie to Battery GND & Arduino GND! |
| L298N Driver | 12V terminal | Battery Positive (+) | Drives the motors (7.4V - 12V) |
| HC-05 Bluetooth| VCC, GND, TX, RX | 5V, GND, Pin 2, Pin 3| SoftwareSerial (RX/TX via divider) |
| I2C LCD Screen | VCC, GND, SDA, SCL | 5V, GND, A4, A5 | I2C Display |

```
      [7.4V - 12V Battery Pack]
         (+) --------------------- L298N 12V Input Terminal
         (-) --------------------- L298N GND Terminal ---------- Arduino GND
      
      [Arduino logic rails]
         5V  --------------------- LCD VCC, HC-05 VCC, L298N 5V Logic input
         GND --------------------- LCD GND, HC-05 GND, Battery GND
         
      [Arduino Pins]  ---> [L298N Inputs]
        Pin 5 (PWM)   ---> ENA (Left motor speed control)
        Pin 7         ---> IN1 (Left motor forward direction)
        Pin 8         ---> IN2 (Left motor backward direction)
        Pin 4         ---> IN3 (Right motor forward direction)
        Pin 10        ---> IN4 (Right motor backward direction)
        Pin 6 (PWM)   ---> ENB (Right motor speed control)
        
      [Arduino Pins]  ---> [I2C LCD & HC-05 Bluetooth]
        A4 (SDA)      ---> LCD SDA
        A5 (SCL)      ---> LCD SCL
        Pin 2 (RX)    <--- HC-05 TXD
        Pin 3 (TX)    ---> [ 1k Resistor ] ---> HC-05 RXD (with 2k pull-down to GND)
```

## How to Run the Code
1. Securely mount components on your robot car chassis.
2. Wire the power circuit. Double check that battery power goes to the L298N driver input, and that the Arduino GND is connected to the L298N GND terminal.
3. Open the [RobotCarGraduation.ino](RobotCarGraduation/RobotCarGraduation.ino) file.
4. Upload to the Arduino.
5. Connect your mobile terminal app to the HC-05 Bluetooth module.
6. Send commands:
   - `F` for Forward
   - `B` for Backward
   - `L` for Left Spin
   - `R` for Right Spin
   - `S` for Stop
   - `+` / `-` to adjust speed.
7. Observe vehicle movement, and check the LCD screen to verify that it prints the direction and speed.
