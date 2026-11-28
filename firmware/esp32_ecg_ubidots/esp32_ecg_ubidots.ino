/*
  ESP32 + AD8232 -> Ubidots starter example

  Newly written starter code, not recovered original firmware. It sends
  one GPIO34 ADC reading per second for a basic connectivity demo. This rate
  does not capture an ECG waveform or provide diagnostic information.

  Wiring: OUT->GPIO34, LO+->GPIO25, LO-->GPIO26, GND->GND.
  Power the sensor from 3V3 only if your specific AD8232 module supports it.

  Install PubSubClient. Copy secrets.example.h to secrets.h and fill it in.
*/

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>
#include "secrets.h"

constexpr int ECG_PIN = 34;
constexpr int LO_PLUS_PIN = 25;
constexpr int LO_MINUS_PIN = 26;
constexpr char MQTT_HOST[] = "industrial.api.ubidots.com";
constexpr uint16_t MQTT_TLS_PORT = 8883;
constexpr char VARIABLE_LABEL[] = "ecg_value";
constexpr char MQTT_TOPIC[] = "/v1.6/devices/esp32_ecg";
constexpr unsigned long PUBLISH_INTERVAL_MS = 1000;

WiFiClientSecure secureClient;
PubSubClient mqttClient(secureClient);
unsigned long lastPublishMs = 0;
bool clockReady = false;

bool synchronizeClock() {
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  const unsigned long startedAt = millis();
  while (time(nullptr) < 1700000000 && millis() - startedAt < 30000) {
    delay(500);
  }
  if (time(nullptr) < 1700000000) {
    Serial.println("Network time unavailable; TLS certificate checks cannot proceed.");
    return false;
  }
  return true;
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println(" connected.");
}

bool connectUbidots() {
  while (WiFi.status() == WL_CONNECTED && !mqttClient.connected()) {
    Serial.println("Connecting to Ubidots MQTT over TLS...");
    // Ubidots token is the MQTT username; password is blank.
    if (mqttClient.connect("esp32-ecg-device", UBIDOTS_TOKEN, "")) {
      Serial.println("Connected to Ubidots.");
      return true;
    }
    Serial.print("MQTT connection failed, state=");
    Serial.println(mqttClient.state());
    delay(3000);
  }
  return mqttClient.connected();
}

void setup() {
  Serial.begin(115200);
  pinMode(ECG_PIN, INPUT);
  pinMode(LO_PLUS_PIN, INPUT);
  pinMode(LO_MINUS_PIN, INPUT);

  // Use the current Ubidots CA PEM. Keep certificate validation enabled.
  secureClient.setCACert(UBIDOTS_ROOT_CA);
  mqttClient.setServer(MQTT_HOST, MQTT_TLS_PORT);

  connectWiFi();
  clockReady = synchronizeClock();
  if (clockReady) connectUbidots();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
    clockReady = synchronizeClock();
  }
  if (!clockReady) {
    clockReady = synchronizeClock();
    if (!clockReady) return;
  }
  if (!mqttClient.connected() && !connectUbidots()) return;
  mqttClient.loop();

  const unsigned long now = millis();
  if (now - lastPublishMs < PUBLISH_INTERVAL_MS) return;
  lastPublishMs = now;

  const int ecgReading = analogRead(ECG_PIN);
  const int loPlusLevel = digitalRead(LO_PLUS_PIN);
  const int loMinusLevel = digitalRead(LO_MINUS_PIN);
  Serial.printf("GPIO34 ADC=%d  LO+=%d  LO-=%d\n",
                ecgReading, loPlusLevel, loMinusLevel);

  char payload[48];
  snprintf(payload, sizeof(payload), "{\"%s\":%d}",
           VARIABLE_LABEL, ecgReading);
  if (!mqttClient.publish(MQTT_TOPIC, payload)) {
    Serial.println("Publish failed.");
  }
}
