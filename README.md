# SMERS SYSTEM V4.0
## Smart Mall Emergency Response System

### Project Overview

SMERS is an Arduino-based emergency response system designed
for shopping malls. The system monitors temperature in two
different sectors and provides automatic warnings when
dangerous conditions are detected.

The project was developed using Arduino Uno and the Wokwi
simulation platform.

### Project Goals

- Detect dangerous temperature levels.
- Identify the affected sector.
- Activate visual and sound alarms.
- Simulate an automatic sprinkler system.
- Display system status in real time.
- Simulate sound detection.

### Hardware Components

- Arduino Uno
- 2 DHT22 temperature sensors
- LCD 16x2 I2C display
- Red and blue LEDs
- Buzzer
- Push buttons
- Potentiometer
- Resistors
- Connecting wires

### Main Features

- Temperature monitoring in Sector A and Sector B
- Automatic emergency alerts
- Manual fire alarm activation
- Alarm reset function
- Sprinkler simulation
- Sound detection simulation
- Real-time LCD information
- Serial Monitor output

### Working Principle

The Arduino receives temperature readings from both sensors.
When a dangerous temperature is detected, the system activates
the corresponding warning indicators and emergency response.

The LCD displays information about the current system status.
The FIRE button allows manual alarm activation, while the
RESET button is used to reset the alarm.

A potentiometer is used to simulate sound sensor readings
in Wokwi.

### Project Files

- sketch.ino - Arduino source code
- diagram.json - Circuit diagram and connections
- libraries.txt - Required libraries
- wokwi-project.txt - Wokwi project information

### Development Plan

1. Research and project planning
2. Component selection
3. Circuit design
4. Arduino programming
5. Prototype simulation
6. Testing and improvements
7. Final documentation

### Risks and Limitations

- Incorrect sensor readings
- Hardware or power supply failure
- False alarms
- Limited simulation of real emergency conditions

This project is an educational prototype and is not intended
to replace a certified fire protection system.

### Future Improvements

- Real smoke sensors
- Additional monitoring sectors
- Wireless notifications
- Central monitoring dashboard
- Emergency backup power

### Development Tools

- Arduino
- Wokwi
- C++
- GitHub

### Conclusion

SMERS demonstrates how microcontrollers, sensors and
automation can be combined to create an emergency monitoring
system for a shopping mall.

### Author

Rakhmatillo Mirzadavlatov

Riga Nordic University

Information Systems

Course Project 2026
