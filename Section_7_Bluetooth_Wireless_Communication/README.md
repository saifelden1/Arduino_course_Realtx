# Section 7: Send and Receive Data over the Air (Bluetooth)

This session introduces wireless serial communications. We will hook up an HC-05/HC-06 Bluetooth module and control an LED remotely from a smartphone app.

## Key Concepts Covered
- **Wireless Serial Link**: Transmitting serial UART data over the air using Radio Frequency (RF).
- **Bluetooth Module Pins**: Pinouts of HC-05/HC-06 modules: VCC, GND, TXD (Transmit), RXD (Receive).
- **Voltage Level Shifting**: Why 5V logic output from Arduino TX must be scaled down to 3.3V to protect the HC-05 RXD pin.
- **Hardware Serial (Pins 0/1)**: Used by Arduino for programming and computer logging.
- **Software Serial Library**: Using the `<SoftwareSerial.h>` library to emulate UART ports on general digital pins, avoiding conflict with USB upload lines.

## Hands-on Project: Bluetooth LED Remote Controller
We program our Arduino to listen for characters sent wirelessly from a smartphone. Sending a character '1' turns on Pin 13 LED, '0' turns it off, and 's' triggers a response message back to the phone reporting the LED's state.

### Components Needed
- Arduino Board & Breadboard
- 1x HC-05 (or HC-06) Bluetooth Serial Module
- 1x 1k-ohm Resistor and 1x 2k-ohm Resistor (for voltage divider logic protection)
- 1x LED & 1x 220-ohm Resistor (optional, or use onboard LED 13)
- Jumper Wires

### Wiring Diagram
| Component | HC-05 Pin | Arduino Pin | Notes |
| --- | --- | --- | --- |
| HC-05 Module | VCC | 5V | Power source |
| HC-05 Module | GND | GND | Ground |
| HC-05 Module | TXD | Digital Pin 2 | Connects to Arduino RX (Software Serial) |
| HC-05 Module | RXD | Resistor Divider / Pin 3 | Connects to Arduino TX (Software Serial) via level shifter |

```
  [HC-05 Bluetooth Module]
  VCC ------------------- 5V
  GND ------------------- GND
  TXD ------------------- Pin 2 (Arduino Rx)
  RXD ------------------- [ 1k Resistor ] ------ Pin 3 (Arduino Tx)
                               |
                        [ 2k Resistor ]
                               |
                              GND (Voltage Divider: scales 5V TX down to 3.3V RXD)
```

## How to Run the Code
1. Open the [BluetoothLEDControl.ino](BluetoothLEDControl/BluetoothLEDControl.ino) file.
2. Upload the sketch to the Arduino. Note: because we use SoftwareSerial on Pins 2 and 3, you **do not** need to disconnect the Bluetooth wires while uploading!
3. Install a free Bluetooth Serial terminal app on your phone (e.g. *Serial Bluetooth Terminal* on Android or *HM10 Bluetooth Serial* on iOS).
4. Pair your phone with the module (default pin code is usually `1234` or `0000`).
5. Open the app, connect to the HC-05, and type commands: `1` to turn ON the LED, `0` to turn it OFF, and `s` to get LED status.
