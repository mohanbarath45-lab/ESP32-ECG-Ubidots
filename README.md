# ESP32 ECG to Ubidots

Starter firmware for an ESP32 Dev Module connected to an AD8232 ECG sensor, publishing readings to Ubidots over MQTT.

> **This is newly written starter code, not the original recovered firmware.** The original working `.ino` source has not been supplied.

## Hardware and wiring

| AD8232 signal | ESP32 Dev Module pin |
| --- | --- |
| OUT | GPIO34 (analog input) |
| LO+ | GPIO25 |
| LO- | GPIO26 |
| GND | GND |
| 3.3V | 3V3, only if supported by your AD8232 board |

Check your specific module's labels and voltage requirements before connecting power.

## Firmware

Open [`esp32_ecg_ubidots.ino`](firmware/esp32_ecg_ubidots/esp32_ecg_ubidots.ino). This basic connectivity example reads GPIO34 once per second and publishes the value as `ecg_value`. That rate is for checking the connection and viewing slow trends; it cannot capture or reconstruct an ECG waveform and is not diagnostic. LO+ and LO- levels are printed to Serial for observation.

The sketch uses the Arduino `PubSubClient` library and Ubidots settings:

| Setting | Value |
| --- | --- |
| MQTT host | `industrial.api.ubidots.com` |
| MQTT TLS port | `8883` |
| Device label | `esp32_ecg` |
| Variable label | `ecg_value` |

## Setup

1. In Arduino IDE, select **ESP32 Dev Module** and install **PubSubClient**.
2. In the firmware folder, copy [`secrets.example.h`](firmware/esp32_ecg_ubidots/secrets.example.h) to `secrets.h`.
3. Add your Wi-Fi name/password and Ubidots token to the private `secrets.h`. Paste the current Ubidots MQTT CA certificate into `UBIDOTS_ROOT_CA`; the sketch checks the certificate and uses TLS.
4. Keep `secrets.h` private. The repository `.gitignore` excludes this file. Never put real credentials in a public commit.
5. Connect the sensor, upload the sketch, and open Serial Monitor at 115200 baud to see the ADC and lead-status pin readings.

Ubidots MQTT uses the account token as the username and a blank password. The sketch targets `/v1.6/devices/esp32_ecg` with the `ecg_value` variable.

## Safety and scope

This is an educational electronics and data-visualization example, not a medical device. Do not use it to diagnose, monitor, or make health decisions. Follow the sensor manufacturer's directions and get qualified supervision for any human-connected testing. Never connect a person to a circuit that is connected to mains-powered or unsafe equipment.

## License

MIT License; see [LICENSE](LICENSE).
