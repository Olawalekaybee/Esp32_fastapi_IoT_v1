#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

namespace {
constexpr unsigned long kSendIntervalMs = 10000;
constexpr unsigned long kWifiTimeoutMs = 20000;

unsigned long lastSendTime = 0;

void logDivider() {
    Serial.println(F("-----------------------------"));
}

bool connectToWiFi() {
    if (WiFi.status() == WL_CONNECTED) {
        return true;
    }

    Serial.printf("Connecting to WiFi SSID: %s\n", WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    const unsigned long startAttemptTime = millis();

    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < kWifiTimeoutMs) {
        delay(500);
        Serial.print(F("."));
    }

    Serial.println();

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println(F("WiFi connection failed"));
        return false;
    }

    Serial.println(F("WiFi connected"));
    Serial.print(F("ESP32 IP address: "));
    Serial.println(WiFi.localIP());
    return true;
}

float readTemperature() {
    // TODO: Replace with real sensor reading, e.g. DHT22, BME280, DS18B20.
    return 28.5f;
}

float readHumidity() {
    // TODO: Replace with real sensor reading, e.g. DHT22 or BME280.
    return 65.2f;
}

String buildSensorPayload(float temperature, float humidity) {
    StaticJsonDocument<256> jsonDoc;
    jsonDoc["device_id"] = DEVICE_ID;
    jsonDoc["temperature"] = temperature;
    jsonDoc["humidity"] = humidity;
    jsonDoc["status"] = "online";

    String payload;
    serializeJson(jsonDoc, payload);
    return payload;
}

bool sendSensorData(float temperature, float humidity) {
    if (!connectToWiFi()) {
        return false;
    }

    HTTPClient http;
    http.setTimeout(10000);

    if (!http.begin(API_URL)) {
        Serial.println(F("Failed to initialize HTTP client"));
        return false;
    }

    http.addHeader("Content-Type", "application/json");
    http.addHeader("x-api-key", API_KEY);

    const String requestBody = buildSensorPayload(temperature, humidity);

    Serial.println(F("Sending payload:"));
    Serial.println(requestBody);

    const int httpResponseCode = http.POST(requestBody);

    if (httpResponseCode <= 0) {
        Serial.print(F("HTTP request failed: "));
        Serial.println(http.errorToString(httpResponseCode));
        http.end();
        return false;
    }

    const String response = http.getString();

    Serial.print(F("HTTP response code: "));
    Serial.println(httpResponseCode);
    Serial.println(F("Server response:"));
    Serial.println(response);

    http.end();
    return httpResponseCode >= 200 && httpResponseCode < 300;
}
}  // namespace

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println(F("ESP32 FastAPI IoT Client starting..."));
    connectToWiFi();
}

void loop() {
    const unsigned long currentTime = millis();

    if (currentTime - lastSendTime < kSendIntervalMs) {
        return;
    }

    lastSendTime = currentTime;

    const float temperature = readTemperature();
    const float humidity = readHumidity();

    const bool success = sendSensorData(temperature, humidity);

    Serial.println(success ? F("Sensor data sent successfully") : F("Failed to send sensor data"));
    logDivider();
}
