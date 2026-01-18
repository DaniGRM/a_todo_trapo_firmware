#include "api/api_client.h"

ApiClient::ApiClient(const char* serverUrl)
: _serverUrl(serverUrl) {}

bool ApiClient::isWifiConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

bool ApiClient::connectWifi(const char* ssid, const char* password, unsigned long timeoutMs) {
    if (WiFi.status() == WL_CONNECTED) return true;

    WiFi.disconnect(true);
    delay(500);
    WiFi.begin(ssid, password);

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        if (millis() - start > timeoutMs) {
            return false;
        }
    }
    return true;
}

ApiResponse ApiClient::poll() {
    ApiResponse response;
    response.valid = false;
    response.hasColor = false;
    response.httpCode = -1;

    if (WiFi.status() != WL_CONNECTED) {
        return response;
    }

    HTTPClient http;
    http.begin(_serverUrl);
    http.addHeader("Content-Type", "application/json");

    int httpCode = http.POST("{}");
    response.httpCode = httpCode;

    if (httpCode == 200) {
        String payload = http.getString();

        StaticJsonDocument<256> doc;
        DeserializationError error = deserializeJson(doc, payload);

        if (!error && doc.containsKey("color")) {
            const char* colorStr = doc["color"];

            if (colorStr && strlen(colorStr) == 7 && colorStr[0] == '#') {
                unsigned int r, g, b;

                if (sscanf(colorStr, "#%02x%02x%02x", &r, &g, &b) == 3) {
                    response.r = (uint8_t)r;
                    response.g = (uint8_t)g;
                    response.b = (uint8_t)b;

                    response.valid = true;
                    response.hasColor = true;
                }
            }
        }
    }

    http.end();
    return response;
}