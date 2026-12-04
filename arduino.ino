#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const uint8_t soundPin = A0;
const uint8_t greenLED = 3;
const uint8_t yellowLED = 4;
const uint8_t redLED = 5;
const uint8_t buzzer = 6;
const uint8_t button1 = 7;
const uint8_t button2 = 8;

// These are relative peak-to-peak ADC readings, not calibrated dB values.
const int moderateThreshold = 100;
const int loudThreshold = 250;
const int thresholdHysteresis = 12;

const unsigned long sampleWindowUs = 35000;
const unsigned long debounceMs = 35;
const unsigned long displayIntervalMs = 400;
const unsigned long serialIntervalMs = 200;

struct ButtonState {
  uint8_t pin;
  bool stableState;
  bool lastReading;
  unsigned long lastChange;
};

enum SoundStatus {
  QUIET,
  MODERATE,
  LOUD
};

ButtonState buzzerButton = {button1, HIGH, HIGH, 0};
ButtonState displayButton = {button2, HIGH, HIGH, 0};

bool buzzerEnabled = true;
bool displayMode = false;
int noiseValue = 0;
SoundStatus soundStatus = QUIET;
unsigned long lastDisplayUpdate = 0;
unsigned long lastSerialUpdate = 0;

bool wasPressed(ButtonState &button) {
  bool reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastReading = reading;
    button.lastChange = millis();
  }

  if (millis() - button.lastChange >= debounceMs &&
      reading != button.stableState) {
    button.stableState = reading;
    return button.stableState == LOW;
  }

  return false;
}

void readSound() {
  unsigned long start = micros();
  int minimum = 1023;
  int maximum = 0;

  while (micros() - start < sampleWindowUs) {
    int reading = analogRead(soundPin);
    if (reading < minimum) minimum = reading;
    if (reading > maximum) maximum = reading;
  }

  noiseValue = maximum - minimum;
}

void updateSoundStatus() {
  switch (soundStatus) {
    case QUIET:
      if (noiseValue >= loudThreshold) {
        soundStatus = LOUD;
      } else if (noiseValue >= moderateThreshold) {
        soundStatus = MODERATE;
      }
      break;

    case MODERATE:
      if (noiseValue >= loudThreshold) {
        soundStatus = LOUD;
      } else if (noiseValue < moderateThreshold - thresholdHysteresis) {
        soundStatus = QUIET;
      }
      break;

    case LOUD:
      if (noiseValue < moderateThreshold - thresholdHysteresis) {
        soundStatus = QUIET;
      } else if (noiseValue < loudThreshold - thresholdHysteresis) {
        soundStatus = MODERATE;
      }
      break;
  }
}

const char *statusName() {
  switch (soundStatus) {
    case MODERATE: return "MODERATE";
    case LOUD: return "LOUD";
    default: return "QUIET";
  }
}

void controlWarnings() {
  digitalWrite(greenLED, soundStatus == QUIET ? HIGH : LOW);
  digitalWrite(yellowLED, soundStatus == MODERATE ? HIGH : LOW);
  digitalWrite(redLED, soundStatus == LOUD ? HIGH : LOW);
  digitalWrite(buzzer, soundStatus == LOUD && buzzerEnabled ? HIGH : LOW);
}

void updateDisplay() {
  if (millis() - lastDisplayUpdate < displayIntervalMs) return;
  lastDisplayUpdate = millis();

  lcd.setCursor(0, 0);
  if (displayMode) {
    lcd.print("Sound Status:   ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(statusName());
  } else {
    lcd.print("Sound Level     ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print("Level: ");
    lcd.print(noiseValue);
  }
}

void handleSerialCommands() {
  while (Serial.available() > 0) {
    char command = Serial.read();
    if (command == 'B' || command == 'b') {
      buzzerEnabled = !buzzerEnabled;
    } else if (command == 'D' || command == 'd') {
      displayMode = !displayMode;
    }
  }
}

void printSerialData() {
  if (millis() - lastSerialUpdate < serialIntervalMs) return;
  lastSerialUpdate = millis();

  Serial.print("{\"reading\":");
  Serial.print(noiseValue);
  Serial.print(",\"status\":\"");
  Serial.print(statusName());
  Serial.print("\",\"buzzerEnabled\":");
  Serial.print(buzzerEnabled ? "true" : "false");
  Serial.print(",\"displayMode\":");
  Serial.print(displayMode ? "true" : "false");
  Serial.println("}");
}

void setup() {
  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);

  buzzerButton.lastChange = millis();
  displayButton.lastChange = millis();

  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SOUND GUARDIAN");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(1200);
  lcd.clear();
}

void loop() {
  readSound();
  handleSerialCommands();

  if (wasPressed(buzzerButton)) buzzerEnabled = !buzzerEnabled;
  if (wasPressed(displayButton)) displayMode = !displayMode;

  updateSoundStatus();
  controlWarnings();
  updateDisplay();
  printSerialData();
}
