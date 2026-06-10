```cpp
#include <Arduino.h>
#include <WiFiConnect.h>

// ============================================================================
// WIFI CONFIGURATION
// ============================================================================

const char* const WIFI_SSIDS[] =
{
    "wifi1",
    "wifi2",
    "wifi3"
};

const char* const WIFI_PASSWORDS[] =
{
    "password1",
    "password2",
    "password3"
};

const char* const DEVICE_HOSTNAME = "ESP32-Test";

// ============================================================================

WifiInfo wifiInfo;

// ============================================================================

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println(F("========================================"));
    Serial.println(F("WiFiConnect Example"));
    Serial.println(F("========================================"));

    // Blocking mode:
    // Wait until a valid WiFi connection is established.

    wifiConnectAndCheck(
        WIFI_SSIDS,
        WIFI_PASSWORDS,
        wifiInfo,
        -1,
        DEVICE_HOSTNAME
    );

    Serial.println(F("Setup completed."));
}

void loop()
{
    // Non-blocking monitoring.
    // Automatically reconnects if WiFi is lost.

    bool connected = wifiConnectAndCheck(
        WIFI_SSIDS,
        WIFI_PASSWORDS,
        wifiInfo,
        0,
        DEVICE_HOSTNAME
    );

    static uint32_t lastPrint = 0;

    if (millis() - lastPrint > 10000)
    {
        lastPrint = millis();

        Serial.println();
        Serial.println(F("----- WiFi Status -----"));

        if (connected)
        {
            Serial.printf("SSID    : %s\n", wifiInfo.ssid);
            Serial.printf("IP      : %s\n", wifiInfo.ip);
            Serial.printf("RSSI    : %ld dBm\n", (long)wifiInfo.rssi);
            Serial.printf("Quality : %u %%\n", wifiInfo.quality);
        }
        else
        {
            Serial.println(F("Disconnected"));
        }
    }
}
```
