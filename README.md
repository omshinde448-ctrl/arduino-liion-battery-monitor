
# Arduino Li-ion Battery Monitor

An Arduino-based project designed to monitor a Lithium-ion battery using voltage, current and temperature sensors.

The system collects battery-related information, processes the readings using Arduino UNO and displays the results on a 0.96-inch OLED display. It also uses relay modules to control the charging and load connections.

## Circuit Diagram

The following circuit diagram shows the main components and their connections with the Arduino UNO.

![Arduino Li-ion Battery Monitor](battery_monitor_circuit.png)

## About the Project

The main idea behind this project is to make battery monitoring simple using easily available electronic components.

By combining different sensors with Arduino UNO, the system can monitor important battery parameters and provide useful information about the battery condition.

## Components Used

| Component | Purpose |
|---|---|
| Arduino UNO | Main controller |
| ACS712 Current Sensor | Current measurement |
| LM35 Temperature Sensor | Temperature measurement |
| 0.96-inch OLED Display (SSD1306) | Display |
| 2-Channel Relay Module | Charger and load control |
| Lithium-ion Battery (1S) | Battery monitoring |
| TP4056 Charging Module | Battery charging |
| Resistors | Voltage sensing |
| Connecting Wires | Circuit connections |

## Working Principle

The system works by collecting information from three main sensors.

### 1. Battery Voltage Monitoring

Battery voltage is measured through a voltage-sensing circuit connected to Arduino analog pin A0.

### 2. Current Monitoring

The ACS712 current sensor measures charging and discharging current. Its output is connected to analog pin A1.

### 3. Temperature Monitoring

The LM35 temperature sensor measures temperature and sends its analog output to pin A2.

### 4. Data Display

Arduino processes the sensor readings and displays battery voltage, current and temperature on the OLED screen.

### 5. Relay Control

Two relay modules are used to control the charger and load connections through digital pins D7 and D8.

## Pin Connections

| Component | Arduino UNO Pin |
|---|---|
| Battery Voltage Sensor | A0 |
| ACS712 Output | A1 |
| LM35 Output | A2 |
| OLED SDA | A4 |
| OLED SCL | A5 |
| Charger Relay | D7 |
| Load Relay | D8 |

## Key Features

- Battery voltage monitoring
- Charging and discharging current measurement
- Temperature monitoring
- OLED-based data display
- Estimated battery percentage
- Estimated charging time
- Relay-based charger and load control

*Note: Battery percentage and charging-time values are software-based estimates and may vary depending on battery condition and sensor calibration.*

## Software and Libraries

The project uses Arduino IDE for programming and the following libraries for OLED communication.

- Arduino IDE
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Project Structure

```text
arduino-liion-battery-monitor/
│
├── battery_monitor/
│   └── battery_monitor.ino
│
├── battery_monitor_circuit.png
│
└── README.md
```

## Future Scope

- Improve battery percentage estimation.
- Improve voltage and current measurement accuracy.
- Add advanced battery protection.
- Improve the OLED display interface.
- Add more battery monitoring features.

## Safety Note

This project focuses on battery monitoring and basic control. It is not a complete or certified Battery Management System (BMS).

Proper battery protection, voltage limits, current ratings and temperature limits must be considered when working with Lithium-ion batteries.

## Author

**Om Shinde**

GitHub: [omshinde448-ctrl](https://github.com/omshinde448-ctrl)

Project Repository: [Arduino Li-ion Battery Monitor](https://github.com/omshinde448-ctrl/arduino-liion-battery-monitor)

---

An electronics project focused on Arduino, sensor interfacing and Lithium-ion battery monitoring.
