// Copy this file to secrets.h in this folder and fill in your values.
// Never commit secrets.h, real Wi-Fi credentials, or an Ubidots token.

#pragma once

#define WIFI_SSID "YOUR_WIFI_NETWORK"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"
#define UBIDOTS_TOKEN "YOUR_UBIDOTS_TOKEN"

// Paste the current Ubidots MQTT CA PEM certificate below.
// Get the certificate from Ubidots' official MQTT TLS documentation.
// Keep certificate validation enabled; do not use setInsecure().
static const char UBIDOTS_ROOT_CA[] = R"UBIDOTS_CA(
-----BEGIN CERTIFICATE-----
PASTE_CURRENT_UBIDOTS_CA_CERTIFICATE_HERE
-----END CERTIFICATE-----
)UBIDOTS_CA";
