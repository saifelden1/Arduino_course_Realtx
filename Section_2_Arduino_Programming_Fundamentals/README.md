# Section 2: Arduino Programming Fundamentals

This session dives into coding fundamentals in Arduino. We will build an Interactive Serial Menu that controls an LED based on serial inputs, demonstrating variables, control flow, loops, and communication.

## Key Concepts Covered
- **Arduino Execution Flow**: The startup phase `setup()` and the infinite loop `loop()`.
- **Clean Code & Comments**: Writing self-explanatory, documented code.
- **Variables & Data Types**: Differences between `int`, `float`, `char`, `bool`, and `unsigned long`.
- **Control Flow**: Implementing conditional statements (`if`, `else if`, `else`) and logical operators.
- **Baud Rate**: The speed of serial data transmission (e.g., 9600 bps).
- **Serial Debugging**: Using `Serial.print()` and `Serial.println()` to monitor state variables.
- **Interactive Input**: Reading data from the computer keyboard via the Serial Monitor (`Serial.read()`).

## Hands-on Project: Interactive Serial Menu
We create a console menu system. By opening the Serial Monitor and sending character commands (like '1', '0', '+', '-', 'b', 's'), students can control the behavior of an LED and fetch real-time state feedback from the board.

### Components Needed
- Arduino Board & USB Cable
- Breadboard
- 1x LED
- 1x 220-ohm Resistor
- Jumper Wires

### Wiring Diagram
| Component | Arduino Pin | Connection / Notes |
| --- | --- | --- |
| LED Anode (+) | Digital Pin 9 | Connects to Arduino Pin 9 via a 220-ohm resistor |
| LED Cathode (-) | GND | Connects directly to one of the Arduino GND pins |

```
    Arduino Pin 9   ----> [ 220-Ohm Resistor ] ----> LED Anode (Long Leg)
                                                              |
    Arduino GND     <---------------------------------- LED Cathode (Short Leg)
```

## How to Run the Code
1. Open the [InteractiveSerialMenu.ino](InteractiveSerialMenu/InteractiveSerialMenu.ino) file inside the `InteractiveSerialMenu` folder in the Arduino IDE.
2. Compile and Upload the sketch to the Arduino Uno.
3. Open the **Serial Monitor** in the Arduino IDE (magnifying glass icon in top right).
4. Set the Baud Rate to **9600** and select **New Line** (or Carriage Return).
5. Type character commands in the input box and press Enter (e.g., send `s` for status or `1` to turn ON the LED).
