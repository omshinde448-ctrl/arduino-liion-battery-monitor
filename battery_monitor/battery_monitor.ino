/*
  Single cell battery monitor
  Arduino UNO + small OLED screen
  Shows battery %, readings, time to full and warnings
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 screen(128, 64, &Wire, -1);

#define CHARGE_RELAY 7
#define LOAD_RELAY   8

float cellSize = 2.0;        // my cell is 2000mAh
float battery = 0;           // percentage
float volts, amps, tempC;
unsigned long lastTime;

// warning flags
bool highVolt, lowBatt, tooHot, tooMuchCurrent;

// take 20 readings and average them, so values don't jump around
float readAverage(int pin) {
  analogRead(pin);           // throw away the first one
  long sum = 0;
  for (int i = 0; i < 20; i++) sum += analogRead(pin);
  return sum / 20.0 * 5.0 / 1023.0;
}

// voltage to % (not exact, just a good guess)
float guessPercent(float v) {
  if (v <= 3.0) return 0;
  if (v <= 3.5) return (v - 3.0) * 20;
  if (v <= 3.7) return 10 + (v - 3.5) * 150;
  if (v <= 4.0) return 40 + (v - 3.7) * 133.3;
  if (v <= 4.2) return 80 + (v - 4.0) * 100;
  return 100;
}

void readSensors() {
  volts = readAverage(A0);
  amps  = (readAverage(A1) - 2.5) / 0.185;   // + means charging
  tempC = readAverage(A2) * 100;             // LM35
}

void updateBattery() {
  float hoursPassed = (millis() - lastTime) / 3600000.0;
  lastTime = millis();

  if (abs(amps) < 0.05)
    battery = guessPercent(volts);                     // resting
  else
    battery += amps * hoursPassed / cellSize * 100;    // count charge in/out

  // voltage high and current nearly zero = full
  if (volts >= 4.18 && amps > 0.05 && amps < 0.1) battery = 100;

  battery = constrain(battery, 0, 100);
}

void checkLimits() {
  // two levels for each, so the relay doesn't keep clicking
  if (volts >= 4.25) highVolt = true;
  if (volts < 4.15)  highVolt = false;

  if (volts <= 3.0) lowBatt = true;
  if (volts > 3.2)  lowBatt = false;

  if (tempC >= 45) tooHot = true;
  if (tempC < 40)  tooHot = false;

  if (abs(amps) > 2.5) tooMuchCurrent = true;   // stays till reset

  // relay is ON at LOW, so true (HIGH) switches it off
  digitalWrite(CHARGE_RELAY, highVolt || tooHot || tooMuchCurrent);
  digitalWrite(LOAD_RELAY, lowBatt || tooHot || tooMuchCurrent);
}

void updateScreen() {
  screen.clearDisplay();

  // big battery %
  screen.setTextSize(2);
  screen.setCursor(0, 0);
  screen.print((int)battery);
  screen.print("%");

  // readings
  screen.setTextSize(1);
  screen.setCursor(0, 20);
  screen.print(volts);
  screen.print("V ");
  screen.print(amps);
  screen.print("A ");
  screen.print((int)tempC);
  screen.print("C");

  // what's happening now
  screen.setCursor(0, 34);
  if (highVolt || tooHot || tooMuchCurrent) {
    screen.print("Charging stopped");
  } else if (amps > 0.05) {
    int minsLeft = (100 - battery) / 100 * cellSize / amps * 60;
    screen.print("Full in ");
    screen.print(minsLeft);
    screen.print(" min");
  } else if (amps < -0.05) {
    screen.print("Discharging");
  } else {
    screen.print("Idle");
  }

  // warning line
  screen.setCursor(0, 50);
  if (highVolt)            screen.print("OVER VOLTAGE");
  else if (lowBatt)        screen.print("LOW BATTERY");
  else if (tooHot)         screen.print("TOO HOT");
  else if (tooMuchCurrent) screen.print("OVER CURRENT");
  else                     screen.print("All OK");

  screen.display();
}

void setup() {
  // keep both off while starting
  digitalWrite(CHARGE_RELAY, HIGH);
  digitalWrite(LOAD_RELAY, HIGH);
  pinMode(CHARGE_RELAY, OUTPUT);
  pinMode(LOAD_RELAY, OUTPUT);

  if (!screen.begin(SSD1306_SWITCHCAPVCC, 0x3C)) while (1);   // stop if no screen
  screen.setTextColor(SSD1306_WHITE);

  battery = guessPercent(readAverage(A0));
  lastTime = millis();
}

void loop() {
  readSensors();
  updateBattery();
  checkLimits();
  updateScreen();
  delay(300);
}
