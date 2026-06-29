# Section 1: Electronics & Electrical Foundation

Welcome to the foundation session. In this session, you will learn the core electrical concepts and get your hands dirty with your very first circuit!

## Key Concepts Covered
- **Voltage (V)**: The electric pressure (measured in Volts).
- **Current (I)**: The flow of electric charge (measured in Amperes).
- **Resistance (R)**: The restriction to the flow of current (measured in Ohms).
- **Ohm's Law**: $V = I \times R$. Explaining how to limit LED current using a resistor.
- **Breadboard Skills**: Understanding the bus lines (power rails) and terminal strips.
- **Digital vs Analog**: Discrete states (ON/OFF) vs continuous voltage ranges (0V - 5V).
- **Integrated Circuits (ICs)**: What they are and how they pack complex logic.
- **Embedded Systems**: Computer systems integrated into everyday products.
- **The Arduino**: Introduction to the microcontroller, headers, and the Uno layout.

## Hands-on Project: Basic LED Circuit (Blink)
The first project is connecting an external LED through a current-limiting resistor to the Arduino and programming it to blink at 1-second intervals.

### Components Needed
- Arduino Board (Uno) & USB Cable
- Breadboard
- 1x LED (Red, Green, or Yellow)
- 1x 220-ohm Resistor (Red-Red-Brown-Gold)
- Jumper Wires

### Wiring Diagram
| Component | Arduino Pin | Connection / Notes |
| --- | --- | --- |
| LED Anode (+) | Digital Pin 13 | Connects to Arduino Pin 13 via a 220-ohm resistor |
| LED Cathode (-) | GND | Connects directly to one of the Arduino GND pins |

```
    Arduino Pin 13  ----> [ 220-Ohm Resistor ] ----> LED Anode (Long Leg)
                                                              |
    Arduino GND     <---------------------------------- LED Cathode (Short Leg)
```

## How to Run the Code
1. Open the [Blink.ino](Blink/Blink.ino) file inside the `Blink` folder in the Arduino IDE.
2. Connect your Arduino Uno to your PC via USB.
3. Select **Arduino Uno** under `Tools -> Board` and your COM Port under `Tools -> Port`.
4. Click **Upload** (the right-pointing arrow).
