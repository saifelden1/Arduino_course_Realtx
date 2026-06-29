# Embedded Electronics & Arduino Course

Welcome to the **Realtx Embedded Electronics & Arduino Course**! This is a practical, hands-on learning program designed to take you from foundational electrical concepts all the way to building a fully functional, mobile-controlled robot car.

---

## Course Structure & Syllabus

The course is structured into 8 progressive sessions. Below is an overview of what is covered in each session, along with direct links to the code, explanation guides, and schematics:

| Session | Title | Core Concepts | Hands-on Project | Resources |
| :--- | :--- | :--- | :--- | :--- |
| **1** | [Electronics & Electrical Foundation](file:///e:/Arduino%20course/Section_1_Electronics_Electrical_Foundation) | Voltage, Current, Resistance, Ohm's Law, Breadboard routing, Digital vs Analog, Integrated Circuits, Embedded Systems. | **LED Blink Circuit**: Wiring an LED on a breadboard and controlling it. | [README](file:///e:/Arduino%20course/Section_1_Electronics_Electrical_Foundation/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_1_Electronics_Electrical_Foundation/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_1_Electronics_Electrical_Foundation/Blink/Blink.ino) |
| **2** | [Arduino Programming Fundamentals](file:///e:/Arduino%20course/Section_2_Arduino_Programming_Fundamentals) | Arduino `setup()` and `loop()`, variables, data types, control flow (`if`/`else`), loops (`for`/`while`), Serial communication/debugging. | **Interactive Serial Menu**: LED control via commands sent from Serial Monitor. | [README](file:///e:/Arduino%20course/Section_2_Arduino_Programming_Fundamentals/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_2_Arduino_Programming_Fundamentals/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_2_Arduino_Programming_Fundamentals/InteractiveSerialMenu/InteractiveSerialMenu.ino) |
| **3** | [Analog (INPUT - OUTPUT) & PWM](file:///e:/Arduino%20course/Section_3_Analog_Input_Output_PWM) | ADC (Analog-to-Digital Converter), Voltage dividers, Potentiometers, LDR (Photoresistor), Piezo buzzers, PWM (analog output simulation). | **Pot-to-Buzzer-LED Mapper**: Potentiometer dial controls LED brightness and buzzer pitch. | [README](file:///e:/Arduino%20course/Section_3_Analog_Input_Output_PWM/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_3_Analog_Input_Output_PWM/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_3_Analog_Input_Output_PWM/PotMapper/PotMapper.ino) |
| **4** | [Arduino Timing & Non-Blocking Delay](file:///e:/Arduino%20course/Section_4_Arduino_Timing_Delay_Ultrasonic) | HC-SR04 Ultrasonic sensor operation (echo flight timing), the problem with `delay()`, non-blocking timing via `millis()`. | **Non-blocking Distance Warning**: Speed of warning light flashes adjusts based on proximity. | [README](file:///e:/Arduino%20course/Section_4_Arduino_Timing_Delay_Ultrasonic/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_4_Arduino_Timing_Delay_Ultrasonic/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_4_Arduino_Timing_Delay_Ultrasonic/UltrasonicMillis/UltrasonicMillis.ino) |
| **5** | [Working with Actuators & Motors](file:///e:/Arduino%20course/Section_5_Actuators_Drivers_Motors) | Microchip current constraints, H-Bridge drivers, separation of logic/load power rails, shared common ground, Servos. | **Potentiometer Servo Controller**: Map a potentiometer wiper position to rotate a 9G Servo. | [README](file:///e:/Arduino%20course/Section_5_Actuators_Drivers_Motors/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_5_Actuators_Drivers_Motors/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_5_Actuators_Drivers_Motors/ServoPotControl/ServoPotControl.ino) |
| **6** | [Communication Protocols (I2C/UART/SPI)](file:///e:/Arduino%20course/Section_6_Communication_Protocols_I2C) | Why we use communication buses, I2C addressing and wiring, UART, SPI, pin count compression from 16 to 4 pins. | **Real-time I2C LCD Reader**: Read analog data and show raw ADC + voltage levels on LCD screen. | [README](file:///e:/Arduino%20course/Section_6_Communication_Protocols_I2C/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_6_Communication_Protocols_I2C/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_6_Communication_Protocols_I2C/I2C_LCD_PotDisplay/I2C_LCD_PotDisplay.ino) |
| **7** | [Bluetooth Wireless Communication](file:///e:/Arduino%20course/Section_7_Bluetooth_Wireless_Communication) | Wireless serial transfers over RF, HC-05/HC-06 module wiring, logic level shifting (5V to 3.3V), Software Serial. | **Bluetooth LED Switch**: Control an LED and fetch system reports from a smartphone app. | [README](file:///e:/Arduino%20course/Section_7_Bluetooth_Wireless_Communication/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_7_Bluetooth_Wireless_Communication/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_7_Bluetooth_Wireless_Communication/BluetoothLEDControl/BluetoothLEDControl.ino) |
| **8** | [Graduation Capstone Project](file:///e:/Arduino%20course/Section_8_Graduation_Project_Robot_Car) | Putting it all together: Motor drivers (L298N), Bluetooth control, LCD display state feedback, concurrency. | **Mobile-controlled Robot Car**: Smart RC car driven via mobile app with status feedback. | [README](file:///e:/Arduino%20course/Section_8_Graduation_Project_Robot_Car/README.md) \| [PDF Guide](file:///e:/Arduino%20course/Section_8_Graduation_Project_Robot_Car/Explanation_Guide.pdf) \| [Code](file:///e:/Arduino%20course/Section_8_Graduation_Project_Robot_Car/RobotCarGraduation/RobotCarGraduation.ino) |

---

## Key Differentiators of the Course

- **All-in-one Embedded Program**: Starts from voltage/current physics and progresses to a complete robotic system integrating communication, sensing, and actuation.
- **Hands-on Design**: Every session ends with a working laboratory prototype.
- **Practical Hardware Skills**: Emphasizes safety protocols, motor power rail isolation, shared common grounds, voltage divider level-shifting, and minimizing wire clutter.
- **Modern Code Architecture**: Focuses on professional non-blocking programming methods using the `millis()` clock instead of freezing the MCU with `delay()`.

---

## How to Use these Materials

### 1. Arduino IDE Setup
To run the code files, install the latest [Arduino IDE](https://www.arduino.cc/en/software).

### 2. External Libraries Required
Some sessions use external libraries. Open the Arduino IDE, navigate to `Library Manager` (or press `Ctrl+Shift+I` / `Cmd+Shift+I`), and search for and install:
- **LiquidCrystal I2C** (by Frank de Brabander) - *Required for Section 6, 8*

*Note: Libraries like `Servo`, `Wire`, and `SoftwareSerial` are built into the Arduino IDE and do not need to be installed manually.*

### 3. Loading a Project
Because of Arduino IDE project structure rules, each project file (e.g. `Blink.ino`) resides inside a directory of the exact same name. 
1. Navigate to the session folder.
2. Double click the `.ino` sketch file. It will automatically load in the Arduino IDE.
3. Hook up your Arduino Uno via USB, verify COM port settings in `Tools -> Port`, and click **Upload**.
