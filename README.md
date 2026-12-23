Arduino Li-ion Battery Monitor

An Arduino-based project designed to monitor a Lithium-ion battery using voltage, current and temperature sensors.

The system collects battery-related information, processes the readings using Arduino UNO and displays the results on a 0.96-inch OLED display. It also uses relay modules to control the charging and load connections.

About the Project

The main purpose of this project is to make battery monitoring simple using easily available electronic components.

By combining different sensors with Arduino UNO, the system can monitor important battery parameters and provide useful information about its condition.

## Circuit Diagram

![Arduino Li-ion Battery Monitor](battery_monitor_circuit.png)

Components Used

- Arduino UNO
- ACS712 Current Sensor
- LM35 Temperature Sensor
- 0.96-inch OLED Display (SSD1306)
- 2-Channel Relay Module
- Lithium-ion Battery (1S)
- TP4056 Charging Module
- Resistors and Connecting Wires

Working Principle

The system uses three main sensing methods:

1. Battery Voltage Monitoring

Battery voltage is measured through the voltage sensing circuit connected to Arduino analog pin A0.

2. Current Monitoring

The ACS712 current sensor measures the charging and discharging current. Its output is connected to A1.

3. Temperature Monitoring

The LM35 temperature sensor measures temperature and sends the analog output to A2.

Arduino processes the collected information and displays the readings on the OLED screen.

The relay modules are used for charger and load control.

Pin Connections

Component| Arduino Pin
Battery Voltage| A0
ACS712 Output| A1
LM35 Output| A2
OLED SDA| A4
OLED SCL| A5
Charger Relay| D7
Load Relay| D8

Software and Libraries

- Arduino IDE
- Adafruit GFX Library
- Adafruit SSD1306 Library

Project Structure

arduino-liion-battery-monitor/
│
├── battery_monitor/
│   └── Arduino code
│
├── circuit/
│   └── circuit-diagram.png
│
└── README.md

Key Features

- Battery voltage monitoring
- Charging and discharging current measurement
- Temperature monitoring
- OLED-based data display
- Estimated battery percentage
- Estimated charging time
- Relay-based charger and load control

Future Scope

- Improved battery percentage calculation
- More accurate sensor readings
- Advanced battery protection
- Better display interface
- Additional battery monitoring features

Author

Om Shinde

GitHub: "omshinde448-ctrl" (https://github.com/omshinde448-ctrl)

Project Repository: "Arduino Li-ion Battery Monitor" (https://github.com/omshinde448-ctrl/arduino-liion-battery-monitor)

---

An electronics project exploring Arduino, sensor interfacing and Lithium-ion battery monitoring.
