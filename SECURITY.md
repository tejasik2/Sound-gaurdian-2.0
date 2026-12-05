
# Security Policy

## SOUND GUARDIAN 2.0

Thank you for helping improve the security, safety and reliability of SOUND GUARDIAN 2.0.

SOUND GUARDIAN 2.0 is an educational Arduino-based noise monitoring system featuring HC-05 Bluetooth communication, RTC timekeeping and MicroSD data logging.

## Supported Versions

| Version | Support |
|---|---|
| 2.0 | Current development version |
| Earlier versions | Not currently supported |

## Reporting a Security Issue

If you discover a security vulnerability or a problem that could affect the safe operation of this project:

1. Do not publicly disclose sensitive information.
2. Document the issue clearly.
3. Contact the project maintainer privately.
4. Include relevant steps to reproduce the issue, if possible.

Please avoid sharing passwords, Bluetooth pairing credentials or other private information in public issues.

## Bluetooth Security

The HC-05 provides Bluetooth serial communication.

Please follow these precautions:

- Pair only with trusted devices.
- Do not share Bluetooth pairing credentials publicly.
- Do not assume that Bluetooth communication is encrypted end-to-end by this application.
- The commands `B` and `D` can change system settings.
- Keep the module disconnected when wireless control is not required.
- Do not send sensitive personal information through Bluetooth telemetry.

The current program does not implement application-level authentication for incoming Bluetooth commands.

## Hardware Safety

- Disconnect power before modifying circuit connections.
- Check all wiring before powering the Arduino.
- Avoid short circuits.
- Use appropriate resistors with LEDs.
- Verify the voltage requirements of the MicroSD module.
- Use a suitable voltage divider or logic-level shifter for the Arduino TX connection to HC-05 RXD.
- Use a common ground for connected modules.
- Do not connect unknown electronic modules without checking their pin labels and voltage requirements.

## Software Safety

- Review code before uploading it to the Arduino Nano.
- Install libraries from trusted sources.
- Avoid uploading passwords, private keys or personal information to GitHub.
- Review external code before including it in the project.
- Check that data written to the MicroSD card does not contain sensitive information.

## Data and Privacy

The system records sound sensor readings, system status, uptime and RTC timestamps.

The CSV log is stored locally on the MicroSD card.

Bluetooth telemetry is transmitted to nearby paired devices. Users should protect access to the device and its stored data.

The project does not intentionally collect personal identity information.

## Disclaimer

SOUND GUARDIAN 2.0 is an educational prototype.

It is not a certified professional noise-measurement device or a replacement for official noise-monitoring equipment.

The project maintainer is not responsible for damage caused by incorrect wiring, improper component selection, unsafe electrical connections or misuse of the Bluetooth interface.
