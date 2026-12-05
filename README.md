
# 🔊 SOUND GUARDIAN 2.0

### Smart Noise Monitoring, Bluetooth Communication & Data Logging System

SOUND GUARDIAN 2.0 is an Arduino Nano-based smart noise monitoring system designed to detect surrounding sound levels and provide real-time alerts.

The system combines sound sensing, an LCD display, LED indicators, a buzzer, HC-05 Bluetooth communication, a DS3231 Real-Time Clock (RTC), and MicroSD data logging.

It aims to promote noise pollution awareness through practical electronics and programming.

## 🌟 Features

- Real-time sound monitoring
- Peak-to-peak sound measurement
- 16×2 I2C LCD display
- Three-level LED warning system
- Active buzzer alert for loud noise
- Two physical push buttons
- Buzzer enable/disable control
- LCD display mode switching
- HC-05 Bluetooth communication
- Wireless sound telemetry in JSON format
- Bluetooth commands for controlling the system
- DS3231 real-time clock
- MicroSD data logging
- CSV file generation
- Serial Monitor telemetry
- Noise-level hysteresis for more stable warnings
- Error reporting for RTC and SD-card problems

## 🛠️ Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino Nano | 1 |
| Analog sound sensor | 1 |
| 16×2 I2C LCD | 1 |
| HC-05 Bluetooth module | 1 |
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
| Voltage divider or logic-level shifter | 1 |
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
| HC-05 TXD → Arduino RX | D2 |
| Arduino TX → HC-05 RXD | D9 |
| MicroSD CS | D10 |
| MicroSD MOSI | D11 |
| MicroSD MISO | D12 |
| MicroSD SCK | D13 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| RTC SDA | A4 |
| RTC SCL | A5 |

### HC-05 Bluetooth Wiring

| HC-05 Pin | Arduino Nano |
|---|---|
| TXD | D2 |
| RXD | D9 through a voltage divider or logic-level shifter |
| GND | GND |
| VCC | Appropriate supply for your breakout board |

**Important:** The HC-05 RXD input uses 3.3V logic. Do not connect the Arduino's 5V TX signal directly to RXD. Check your module's power requirements before connecting VCC.

The LCD and RTC share the Nano's I2C connections (A4 and A5).

### MicroSD SPI Connections

| MicroSD Pin | Arduino Nano |
|---|---|
| CS | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |
| GND | GND |
| VCC | According to module specifications |

Check the MicroSD module's voltage compatibility before powering it.

## 💡 Working Principle

1. The sound sensor detects changes in surrounding sound.
2. The Arduino samples the sensor for 35 milliseconds.
3. It calculates a peak-to-peak reading.
4. The reading is classified into QUIET, MODERATE or LOUD.
5. The LEDs indicate the current sound status.
6. The buzzer activates during LOUD conditions when enabled.
7. The LCD displays the reading or sound status.
8. The HC-05 transmits live telemetry to a paired Bluetooth device.
9. The DS3231 provides date and time information.
10. The MicroSD card records readings in CSV format.

## 🚦 Noise Warning Levels

The current code uses these starting thresholds:

| Status | Reading | Indicator |
|---|---:|---|
| QUIET | Below 100 | Green LED |
| MODERATE | 100–249 | Yellow LED |
| LOUD | 250 or above | Red LED + Buzzer |

The program uses hysteresis to help prevent rapid switching between warning levels.

**Note:** These are relative peak-to-peak ADC readings, not calibrated sound measurements in decibels (dB). Actual thresholds may need adjustment for the sound sensor.

## 📱 HC-05 Bluetooth Communication

The HC-05 module provides wireless serial communication at **9600 baud**.

The system transmits JSON telemetry every 500 milliseconds.

Example telemetry:

```json
{
  "reading": 120,
  "status": "MODERATE",
  "buzzerEnabled": true,
  "displayMode": false,
  "timestamp": "2026-12-05 10:30:00",
  "rtcAvailable": true,
  "sdLogging": true
}
```

The example values are illustrative.

### Bluetooth Commands

| Command | Function |
|---|---|
| B or b | Toggle buzzer |
| D or d | Switch LCD display mode |

Commands can also be entered through the Arduino Serial Monitor.

## ⏰ RTC and Data Logging

The DS3231 RTC provides date and time information.

The MicroSD card stores readings in:

`SOUND.CSV`

### Recorded Information

- Timestamp
- Uptime in milliseconds
- Peak-to-peak sound reading
- Sound status
- Buzzer enabled status
- RTC availability

Data logging is attempted every second.

If the RTC is unavailable, the timestamp is recorded as `RTC_UNAVAILABLE`.

If the SD card cannot be initialized, the program reports an error.

## 🎮 Physical Button Controls

| Button | Function |
|---|---|
| Button 1 | Toggle buzzer |
| Button 2 | Switch LCD display mode |

Both buttons use internal pull-up resistors and software debouncing.

## 💻 Software Requirements

- Arduino IDE
- Arduino Nano board support
- LiquidCrystal_I2C library
- RTClib by Adafruit
- SoftwareSerial library
- SPI library
- SD library

SoftwareSerial, SPI and SD are normally included with Arduino AVR Boards.

## 🚀 Installation and Upload

1. Download or clone this repository.
2. Open the `.ino` file in Arduino IDE.
3. Install the required external libraries.
4. Select Arduino Nano.
5. Select the correct COM port.
6. Select the appropriate processor setting.
7. Verify all hardware connections.
8. Upload the program.
9. Open Serial Monitor at 9600 baud.
10. Pair a compatible Bluetooth device with the HC-05.
11. Test the LCD, LEDs, buzzer, RTC, SD card and Bluetooth communication.

## 🎯 Project Objectives

- Promote awareness about noise pollution.
- Encourage quieter surroundings.
- Demonstrate practical applications of embedded systems.
- Introduce wireless communication using Bluetooth.
- Demonstrate real-time monitoring and data logging.
- Apply electronics and programming to an environmental problem.

## 🔮 Future Improvements

- Calibrated sound measurements in dB
- Daily and weekly noise reports
- Graphical noise analysis
- Improved Bluetooth application interface
- Advanced environmental monitoring
- Better data visualization

## ⚠️ Safety and Limitations

- Disconnect power before changing circuit connections.
- Verify module voltage requirements.
- Use appropriate resistors with LEDs.
- Use voltage-level protection for HC-05 RXD.
- Avoid short circuits.
- The project is an educational prototype.
- It is not a certified professional noise-measurement device.

## 🎓 Project Theme

**Science, Technology, and Innovation for a Sustainable and Viksit Bharat**

---

**SOUND GUARDIAN 2.0**

*Monitor Noise. Connect Smartly. Create a Quieter Future.*
