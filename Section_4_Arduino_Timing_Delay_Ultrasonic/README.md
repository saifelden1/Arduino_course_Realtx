# Section 4: Arduino Timing and Delay with Ultrasonic Sensor

In this session, we investigate sensor integration and advanced timing. We replace blocking delays (`delay()`) with non-blocking code (`millis()`) to make multiple operations run concurrently.

## Key Concepts Covered
- **Ultrasonic Sensors**: Measuring distance by timing high-frequency acoustic echo waves.
- **HC-SR04 Trigger/Echo Cycle**: Sending a 10us trigger pulse and measuring echo return duration.
- **Physics of Sound**: Converting echo time (microseconds) to distance (cm) based on speed of sound (340 m/s).
- **The Problem with delay()**: Blocking delays halt the Arduino MCU, preventing it from reading sensors or responding to serial.
- **Non-blocking timing (millis())**: Reading the system timer clock (milliseconds since power-on) to schedule events.
- **Task Scheduling / State Tracking**: Subtracting past timestamps from current time to check if a task interval has expired.

## Hands-on Project: Non-blocking Proximity Alert
We create a distance monitor. The device measures distance via HC-SR04, prints results to serial, and blinks an alert LED. Crucially, as the target gets closer, the LED blink speed increases in real-time, managed entirely without blocking `delay()` functions.

### Components Needed
- Arduino Board & Breadboard
- 1x HC-SR04 Ultrasonic Distance Sensor
- 1x LED & 1x 220-ohm Resistor
- Jumper Wires

### Wiring Diagram
| Component | Sensor Pin | Arduino Pin | Notes |
| --- | --- | --- | --- |
| HC-SR04 | VCC | 5V | Power supply |
| HC-SR04 | Trig | Digital Pin 11 | Trigger output pulse |
| HC-SR04 | Echo | Digital Pin 12 | Echo pulse input |
| HC-SR04 | GND | GND | Ground connection |
| LED | Anode (+) | Digital Pin 9 | Connects via a 220-ohm resistor |
| LED | Cathode (-) | GND | Ground connection |

```
  [HC-SR04 Ultrasonic Sensor]
  VCC -------------- 5V
  Trig ------------- Pin 11
  Echo ------------- Pin 12
  GND -------------- GND

  [Warning LED]
  Pin 9 (PWM) ------ [ 220R Resistor ] ------ [ LED ] ------ GND
```

## How to Run the Code
1. Open the [UltrasonicMillis.ino](UltrasonicMillis/UltrasonicMillis.ino) file inside the `UltrasonicMillis` folder.
2. Upload the code to your Arduino.
3. Open the Serial Monitor at **9600 Baud**.
4. Hold a flat object (like a book or your hand) in front of the sensor. Move it closer and farther, watching the LED blink speed adapt immediately without lag.
