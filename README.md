
# 🔊 SOUND GUARDIAN 2.0

### Smart Noise Monitoring and Alert System

SOUND GUARDIAN 2.0 is an Arduino Nano-based noise monitoring project designed to detect surrounding sound levels and provide real-time alerts.

It uses a sound sensor, LCD display, three LEDs, an active buzzer, a DS3231 Real-Time Clock (RTC), and a MicroSD card for recording noise readings.

The project aims to promote noise pollution awareness and encourage quieter environments.

## 🌟 Features

- Real-time sound-level monitoring
- 16×2 I2C LCD display
- Three-level LED warning system
- Active buzzer alert for loud noise
- Two push buttons for controls
- Buzzer enable/disable function
- LCD display mode switching
- DS3231 real-time clock
- MicroSD data logging
- CSV file generation
- Serial Monitor output in JSON format
- Noise-level hysteresis for more stable warnings

## 🛠️ Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino Nano | 1 |
| Analog sound sensor | 1 |
| 16×2 I2C LCD | 1 |
| DS3231 RTC module | 1 |
| MicroSD card module | 1 |
| MicroSD card | 1 |
| Green LED | 1 |
| Yellow LED | 1 |
| Red LED | 1 |
| 220Ω resistors | 3 |
| Active buzzer | 1 |
| Push buttons | 2 |
| Breadboard | 1 |
| Jumper wires | As required |
| USB power bank | 1 |

## 🔌 Pin Connections

### Arduino Nano Connections

| Component | Arduino Pin |
|---|---|
| Sound Sensor AO | A0 |
| Green LED | D3 |
| Yellow LED | D4 |
| Red LED | D5 |
| Active Buzzer | D6 |
| Button 1 | D7 |
| Button 2 | D8 |
| MicroSD CS | D10 |
| MicroSD MOSI | D11 |
| MicroSD MISO | D12 |
| MicroSD SCK | D13 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| RTC SDA | A4 |
| RTC SCL | A5 |

**Power connections:** Connect the LCD and RTC to the appropriate supply and common GND. Check the MicroSD module's voltage requirements before connecting it.

## 💡 Working Principle

1. The sound sensor detects changes in surrounding sound.
2. The Arduino measures the peak-to-peak sensor reading.
3. The program classifies the reading into three sound levels.
4. LEDs indicate the current sound status.
5. The buzzer provides an alert when the sound level is loud and the buzzer is enabled.
6. The LCD displays the sound reading or sound status.
7. The DS3231 provides date and time information.
8. The MicroSD card stores readings in a CSV file.

## 🚦 Noise Warning Levels

The current code uses these starting thresholds:

| Status | Reading | Indicator |
|---|---:|---|
| Quiet | Below 100 | Green LED |
| Moderate | 100–249 | Yellow LED |
| Loud | 250 or above | Red LED + Buzzer |

The program uses hysteresis to reduce rapid switching between warning levels.

**Note:** These are relative peak-to-peak ADC readings, not calibrated sound measurements in decibels (dB). Actual thresholds may need adjustment.

## ⏰ RTC and Data Logging

The DS3231 RTC provides timestamps for recorded readings.

The MicroSD card stores data in:

`SOUND.CSV`

The CSV file contains:

- Timestamp
- Uptime in milliseconds
- Peak-to-peak sound reading
- Sound status
- Buzzer enabled status
- RTC availability

Data logging is attempted every second.

If the RTC is unavailable, the program records `RTC_UNAVAILABLE` instead of a timestamp.

## 🎮 Controls

### Physical Buttons

| Button | Function |
|---|---|
| Button 1 | Enable or disable buzzer |
| Button 2 | Switch LCD display mode |

### Serial Monitor Commands

| Command | Function |
|---|---|
| B or b | Toggle buzzer |
| D or d | Change display mode |

Serial communication uses **9600 baud**.

## 💻 Software Requirements

- Arduino IDE
- Arduino Nano board support
- LiquidCrystal_I2C library
- RTClib by Adafruit
- SPI library
- SD library

The SPI and SD libraries are normally included with Arduino IDE.

## 🚀 Installation and Upload

1. Download or clone this repository.
2. Open the `.ino` file in Arduino IDE.
3. Install the required external libraries.
4. Select Arduino Nano.
5. Select the correct COM port.
6. Select the appropriate processor setting.
7. Check the circuit connections.
8. Upload the program.
9. Open Serial Monitor at 9600 baud.
10. Check the LCD, LEDs, buzzer, RTC and SD-card operation.

## 📊 Project Objectives

- Promote awareness about noise pollution.
- Encourage quieter surroundings.
- Demonstrate practical applications of embedded systems.
- Introduce real-time monitoring and data logging.
- Apply electronics and programming to an environmental problem.

## 🔮 Future Improvements

- Sound-level calibration in dB using suitable measurement equipment
- Daily and weekly noise reports
- Graphical noise analysis
- Improved data visualization
- Additional environmental monitoring features

## ⚠️ Safety and Limitations

- Disconnect power before changing wiring.
- Verify module voltage requirements.
- Use suitable resistors with LEDs.
- Avoid short circuits.
- The project is an educational prototype.
- It is not a certified professional noise-measurement device.

## 🎯 Project Theme

**Science, Technology, and Innovation for a Sustainable and Viksit Bharat**

## 📁 Repository Structure

```text
SOUND-GUARDIAN-2.0/
│
├── README.md
├── SECURITY.md
├── arudino.ino
└── images/
    └── project.jpg
```

---

**SOUND GUARDIAN 2.0**

*Monitor Noise. Create Awareness. Build a Quieter Future.*
