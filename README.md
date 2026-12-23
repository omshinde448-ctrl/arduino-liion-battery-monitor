# Li-ion Battery Monitor (Arduino)

I wanted to understand how a battery management system works, so I put together this single cell monitor design.

It shows the battery % and time left to full on a small OLED. It also checks voltage, current and temperature, and switches off the charger or load if something goes wrong.

## Parts needed
- Arduino UNO
- 0.96" OLED (SSD1306)
- ACS712 5A current sensor
- LM35 temperature sensor
- 2 channel relay
- Li-ion cell with TP4056 protection module
- Fuse

## Wiring
- Battery + (through 10k) -> A0
- ACS712 out -> A1
- LM35 out -> A2
- OLED SDA -> A4, SCL -> A5
- Charger relay -> D7
- Load relay -> D8

## Libraries
Adafruit SSD1306 and Adafruit GFX

## Note
I haven't tested this on real hardware yet. The % and time are only estimates.

## To do
- Run it in a simulator
- Better % calculation
- Try it with a real cell
