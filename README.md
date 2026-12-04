
# 🔊 SOUND GUARDIAN 2.0

### Smart Noise Monitoring and Alert System

SOUND GUARDIAN 2.0 is an Arduino-based project designed to monitor surrounding sound levels and provide visual and audio warnings when noise increases.

The project aims to promote noise awareness and encourage quieter, healthier environments.

## 🌟 Features

- Real-time sound-level monitoring
- 16×2 LCD display
- Three-level LED warning system
- Active buzzer alert for high noise
- Button to enable or disable the buzzer
- Button to change the LCD display mode
- Arduino Nano-based operation

## 🛠️ Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino Nano | 1 |
| Sound sensor with analog output | 1 |
| 16×2 I2C LCD | 1 |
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

| Component | Arduino Pin |
|---|---|
| Sound Sensor AO | A0 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Green LED | D3 |
| Yellow LED | D4 |
| Red LED | D5 |
| Buzzer | D6 |
| Button 1 | D7 |
| Button 2 | D8 |

**Note:** These are the pin assignments used by the current example code. Confirm your actual wiring before powering the circuit.

## 💡 Working Principle

The sound sensor detects changes in surrounding sound.

The Arduino reads the sensor output and compares it with programmed threshold values.

| Sound Level | Indicator |
|---|---|
| Quiet | Green LED |
| Moderate | Yellow LED |
| Loud | Red LED + Buzzer |

The LCD displays the sensor reading or the current sound status.

## 💻 Software Requirements

- Arduino IDE
- Arduino AVR Boards
- LiquidCrystal I2C library

## 🚀 Installation

1. Download or clone this repository.
2. Open the Arduino IDE.
3. Open the SOUND_GUARDIAN.ino file.
4. Install the LiquidCrystal I2C library.
5. Select Arduino Nano.
6. Select the correct COM port.
7. Upload the program.
8. Power the project using a suitable USB power bank.

## 📊 Important Information

The displayed sound reading is a relative sensor value, not a calibrated sound measurement in decibels (dB).

Threshold values may need adjustment depending on the sound sensor and environment.

## 🎯 Project Objectives

- Promote awareness about noise pollution.
- Encourage quieter surroundings.
- Demonstrate practical use of embedded systems.
- Apply programming and electronics to an environmental problem.

## 🔮 Future Improvements

- Real-time clock integration
- MicroSD data logging
- Daily noise reports
- Improved sound-level calibration
- More advanced noise analysis

## 👨‍🔬 Project Name

**SOUND GUARDIAN 2.0**

### Theme
Science, Technology, and Innovation for a Sustainable and Viksit Bharat.

---

Made for a school science exhibition.
