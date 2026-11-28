# ESP32 ECG to Ubidots

A project outline for an ESP32 Dev Module connected to an AD8232 ECG sensor, with readings intended for an Ubidots dashboard over MQTT.

> **Firmware status:** The original working `.ino` source has not been supplied, so this repository does not include firmware and does not claim to reproduce the original implementation.

## Hardware and wiring

| AD8232 signal | ESP32 Dev Module pin | Purpose |
| --- | --- | --- |
| OUT | GPIO34 | Analog ECG signal input |
| LO+ | GPIO25 | Lead-off status output |
| LO- | GPIO26 | Lead-off status output |
| GND | GND | Common ground |
| 3.3V | 3V3 | Sensor power, if supported by your AD8232 board |

Check the pin labels and voltage requirements printed for your specific AD8232 module before connecting power. GPIO34 is an input-only ESP32 pin, which suits the analog output.

## Planned data path

1. Read the AD8232 analog output on GPIO34 and monitor LO+ / LO- on GPIO25 / GPIO26.
2. Connect to Ubidots using MQTT and the Arduino `PubSubClient` library.
3. Publish the ECG value to the device and variable labels below.

These are project targets, not a claim that firmware is currently present or verified.

## Ubidots MQTT settings

| Setting | Value |
| --- | --- |
| MQTT host | `industrial.api.ubidots.com` |
| Device label | `esp32_ecg` |
| Variable label | `ecg_value` |
| Arduino library | `PubSubClient` |

The Ubidots token and Wi-Fi credentials are private configuration values. Do not commit real credentials. If firmware is added later, provide only a placeholder template such as `secrets.example.h`, and keep the real secrets out of Git.

## Firmware and setup

The exact original `.ino` source is still needed before firmware can be added. Until then, this repository is documentation-only; no upload, sampling rate, MQTT topic format, reconnect behavior, or dashboard configuration is asserted here.

When the source is available, setup instructions can document the required ESP32 board package, `PubSubClient`, private credentials, Ubidots device/variable setup, and upload steps based on the actual code.

## Safety and scope

This is an educational electronics and data-visualization project. It is not a medical device and must not be used to diagnose, monitor, or make decisions about anyone's health. Do not attach an experimental circuit to a person while it is connected to mains-powered or otherwise unsafe equipment. Follow the sensor manufacturer's instructions and get qualified supervision for any human-connected testing.

## License

This project is released under the MIT License; see [LICENSE](LICENSE).
