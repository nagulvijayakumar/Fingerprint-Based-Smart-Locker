 Fingerprint-Based Smart Locker 🔐

An Arduino-based biometric security system that uses fingerprint authentication to control an electronic locker.

Project Overview
This project provides secure locker access using fingerprint verification. An Arduino Uno processes the fingerprint match and controls a relay-operated 12V solenoid lock.

 Features
- Fingerprint-based authentication
- Automatic electronic locking
- Five-second unlocking interval
- LCD status display
- Green LED for successful authentication
- Red LED and buzzer for unsuccessful authentication

 Hardware Components
- Arduino Uno
- Fingerprint sensor
- Relay module
- 12V solenoid lock
- 16×2 I2C LCD
- Green and red LEDs
- Buzzer

 Working Principle
1. The fingerprint sensor scans the user's finger.
2. Arduino verifies the fingerprint against enrolled templates.
3. If matched, the relay activates and unlocks the locker for five seconds.
4. If not matched, the red LED and buzzer indicate denied access.

 Repository Structure
- `src/` – Arduino source code
- `images/` – Project photographs
- `circuit/` – Circuit diagram
- `documentation/` – Project report

 Circuit Diagram
See the `circuit/` folder for the circuit diagram.

 Project Report
See the `documentation/` folder for the detailed project report.

 Applications
- Personal lockers
- College lockers
- Office storage cabinets

Future Improvements
- Multiple-user management
- Access history
- Remote monitoring
- Backup authentication

Developed By
Nagul  
B.E. VLSI  
KPR Institute of Engineering and Technology
