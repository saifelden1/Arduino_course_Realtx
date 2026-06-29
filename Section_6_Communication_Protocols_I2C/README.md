# Section 6: Communication Protocols

In this session, we investigate standard embedded communication protocols. We compare parallel vs serial displays and construct an I2C Liquid Crystal Display (LCD) sensor reader interface.

## Key Concepts Covered
- **The Need for Protocols**: Why we use serial protocols to save microcontroller pins and interface multiple chips.
- **I2C (Inter-Integrated Circuit)**: A synchronous 2-wire bus protocol using SDA (Data) and SCL (Clock) lines, addressing up to 127 devices on a shared bus.
- **UART (Universal Asynchronous Receiver-Transmitter)**: An asynchronous point-to-point interface using TX/RX lines (e.g., Serial Monitor, Bluetooth).
- **SPI (Serial Peripheral Interface)**: A high-speed 4-wire synchronous master-slave serial bus protocol.
- **I2C LCD Backpack**: A helper board that converts parallel LCD pins to a simple 4-wire I2C interface, reducing pin counts from 16 to only 2 control pins (SDA/SCL).

## Hands-on Project: Real-time LCD Sensor Monitor
We write a sketch to read a potentiometer sensor value, compute the equivalent voltage, and display both the raw ADC code and calculated voltage in real-time on an I2C 1602 LCD screen.

### Components Needed
- Arduino Board & Breadboard
- 1x 16x2 Character LCD Screen with I2C Backpack (PCF8574 module pre-soldered)
- 1x Potentiometer (10k)
- Jumper Wires

### Wiring Diagram
| Component | LCD Pin | Arduino Pin | Notes |
| --- | --- | --- | --- |
| I2C LCD | VCC | 5V | Power input |
| I2C LCD | GND | GND | Ground |
| I2C LCD | SDA | A4 (SDA) | Serial Data Line (A4 on Uno) |
| I2C LCD | SCL | A5 (SCL) | Serial Clock Line (A5 on Uno) |
| Potentiometer | Left Pin | GND | Ground |
| Potentiometer | Middle | A0 | Wiper analog input |
| Potentiometer | Right Pin | 5V | Power Reference |

```
  [I2C LCD 1602 Display]
  VCC ------------------- 5V
  GND ------------------- GND
  SDA ------------------- SDA (A4 on Uno)
  SCL ------------------- SCL (A5 on Uno)

  [Potentiometer]
  Left (GND) ------------ GND
  Middle (Wiper) -------- A0
  Right (5V) ------------ 5V
```

## How to Run the Code
1. Make sure the library `LiquidCrystal_I2C` is installed in your Arduino IDE (Library Manager -> Search "LiquidCrystal I2C" -> install by Frank de Brabander).
2. Open the [I2C_LCD_PotDisplay.ino](I2C_LCD_PotDisplay/I2C_LCD_PotDisplay.ino) file.
3. Upload to your Arduino Uno.
4. Turn the potentiometer: values on the LCD display will update instantly, indicating raw codes and mapped voltage values without blinking or flickering.
