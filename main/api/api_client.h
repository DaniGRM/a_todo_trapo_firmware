#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

struct ApiResponse {
    bool valid;
    int httpCode;

    // Color recibido
    bool hasColor;
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

class ApiClient {
public:
    ApiClient(const char* serverUrl);

    bool isWifiConnected() const;
    bool connectWifi(const char* ssid, const char* password, unsigned long timeoutMs = 15000);

    ApiResponse poll();

private:
    const char* _serverUrl;
};

#endif
