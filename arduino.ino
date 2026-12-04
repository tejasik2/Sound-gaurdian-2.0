#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

const uint8_t soundPin = A0;
const uint8_t greenLED = 3;
const uint8_t yellowLED = 4;
const uint8_t redLED = 5;
const uint8_t buzzer = 6;
const uint8_t button1 = 7;
const uint8_t button2 = 8;
const uint8_t sdChipSelect = 10;

const char logFileName[] = "SOUND.CSV";

// These are relative peak-to-peak ADC readings, not calibrated dB values.
const int moderateThreshold = 100;
const int loudThreshold = 250;
const int thresholdHysteresis = 12;

const unsigned long sampleWindowUs = 35000;
const unsigned long debounceMs = 35;
const unsigned long displayIntervalMs = 400;
const unsigned long serialIntervalMs = 200;
const unsigned long logIntervalMs = 1000;
const unsigned long logErrorIntervalMs = 5000;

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
bool rtcAvailable = false;
bool sdAvailable = false;
int noiseValue = 0;
SoundStatus soundStatus = QUIET;
unsigned long lastDisplayUpdate = 0;
unsigned long lastSerialUpdate = 0;
unsigned long lastLogUpdate = 0;
unsigned long lastLogError = 0;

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

void printTwoDigits(Print &output, uint8_t value) {
  if (value < 10) output.print('0');
  output.print(value);
}

void printTimestamp(Print &output, const DateTime &now) {
  output.print(now.year());
  output.print('-');
  printTwoDigits(output, now.month());
  output.print('-');
  printTwoDigits(output, now.day());
  output.print(' ');
  printTwoDigits(output, now.hour());
  output.print(':');
  printTwoDigits(output, now.minute());
  output.print(':');
  printTwoDigits(output, now.second());
}

bool writeLogHeaderIfNeeded() {
  File logFile = SD.open(logFileName, FILE_WRITE);
  if (!logFile) return false;

  if (logFile.size() == 0) {
    logFile.println(F("timestamp,uptime_ms,reading_peak_to_peak,status,buzzer_enabled,rtc_available"));
    if (logFile.getWriteError()) {
      logFile.close();
      return false;
    }
  }
  logFile.close();
  return true;
}

void logSoundData() {
  if (millis() - lastLogUpdate < logIntervalMs) return;
  lastLogUpdate = millis();
  if (!sdAvailable) return;

  File logFile = SD.open(logFileName, FILE_WRITE);
  if (!logFile) {
    if (millis() - lastLogError >= logErrorIntervalMs) {
      Serial.println(F("ERROR: Could not open SOUND.CSV for writing; will retry."));
      lastLogError = millis();
    }
    return;
  }

  if (rtcAvailable) {
    printTimestamp(logFile, rtc.now());
  } else {
    logFile.print(F("RTC_UNAVAILABLE"));
  }

  logFile.print(',');
  logFile.print(millis());
  logFile.print(',');
  logFile.print(noiseValue);
  logFile.print(',');
  logFile.print(statusName());
  logFile.print(',');
  logFile.print(buzzerEnabled ? F("true") : F("false"));
  logFile.print(',');
  logFile.println(rtcAvailable ? F("true") : F("false"));
  bool writeFailed = logFile.getWriteError();
  logFile.close();
  if (writeFailed && millis() - lastLogError >= logErrorIntervalMs) {
    Serial.println(F("ERROR: SD card write failed; will retry."));
    lastLogError = millis();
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
  Serial.print(",\"timestamp\":");
  if (rtcAvailable) {
    Serial.print('"');
    printTimestamp(Serial, rtc.now());
    Serial.print('"');
  } else {
    Serial.print(F("null"));
  }
  Serial.print(",\"rtcAvailable\":");
  Serial.print(rtcAvailable ? "true" : "false");
  Serial.print(",\"sdLogging\":");
  Serial.print(sdAvailable ? "true" : "false");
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
  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SOUND GUARDIAN");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(1200);
  lcd.clear();

  pinMode(sdChipSelect, OUTPUT);
  digitalWrite(sdChipSelect, HIGH);
  if (SD.begin(sdChipSelect)) {
    sdAvailable = true;
    if (writeLogHeaderIfNeeded()) {
      Serial.println(F("SD card ready; logging to SOUND.CSV."));
    } else {
      sdAvailable = false;
      Serial.println(F("ERROR: SD card is present but SOUND.CSV could not be prepared."));
    }
  } else {
    Serial.println(F("ERROR: SD card unavailable; check card, wiring, and CS pin 10."));
  }

  if (rtc.begin()) {
    rtcAvailable = true;
    if (rtc.lostPower()) {
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
      Serial.println(F("WARNING: RTC lost power; set to sketch compile time."));
    }
    Serial.println(F("DS3231 RTC ready."));
  } else {
    Serial.println(F("ERROR: DS3231 RTC unavailable; check I2C wiring and module."));
  }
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
  logSoundData();
}
