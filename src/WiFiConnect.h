#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>

////////////////////////////////////////////////////////////////////////////////
// Dans secret.h:
//
// const char* WIFI_SSID_LIST[] = {"wifi1","wifi2","wifi3"};
// const char* WIFI_PASSWORD_LIST[] = {"pass1","pass2","pass3"};
// const char* const DEVICE_HOSTNAME = "GS-esp32";
//
// Déclaration: 
//
// WifiInfo wifiInfo 
//
// Utilisation dans le setup():
//
//   wifiConnectAndCheck(WIFI_SSID_LIST, WIFI_PASSWORD_LIST, wifiInfo, -1, "MonESP32");
//
// Utilisation dans la loop():
//
//   wifiConnectAndCheck(WIFI_SSID_LIST, WIFI_PASSWORD_LIST, wifiInfo, 0, "MonESP32");
//
//
// Signification de maxAttempts :
//
//   -1 : mode bloquant, essais infinis
//    0 : mode non bloquant, essais infinis
//   >0 : mode non bloquant, nombre d'essais limité
//
//////////////////////////////////////////////////////////////////////////////////

// ============================================================================
// STRUCT INFO WIFI
// ============================================================================

struct WifiInfo
{
    bool connected = false;
    char ssid[33]     = "";
    char ip[16]       = "";
    char gateway[16]  = "";
    char subnet[16]   = "";
    char dns[16]      = "";
    char mac[18]      = "";
    char bssid[18]    = "";
    char hostname[33] = "";
    int32_t rssi = -1000;
    uint8_t quality = 0;
    uint8_t channel = 0;
    uint32_t connectionTimeMs = 0;
    uint32_t attempt = 0;
};

// ============================================================================
// OUTILS
// ============================================================================

inline uint8_t wifiQualityFromRSSI(int32_t rssi)
{
    if (rssi <= -100) return 0;
    if (rssi >= -50)  return 100;
    return static_cast<uint8_t>(2 * (rssi + 100));
}

inline bool wifiIsConnected()
{
    return WiFi.status() == WL_CONNECTED && WiFi.localIP() != IPAddress(0, 0, 0, 0);
}

inline void copyText(char* dest, size_t destSize, const char* src)
{
    if (dest == nullptr || destSize == 0) return;
    snprintf(dest, destSize, "%s", src ? src : "");
}

// ============================================================================
// POWER WIFI
// ============================================================================

inline void wifiPowerDown()
{
    Serial.println(F("[WiFi].........Arret total de la pile"));
    WiFi.disconnect(true, true);
    delay(200);
    esp_wifi_stop();
    esp_wifi_deinit();
    WiFi.mode(WIFI_OFF);
}

inline void wifiPowerUp(const char* hostname)
{
    Serial.println(F("[WiFi].........Initialisation WiFi"));
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(false);
    WiFi.persistent(false);
    WiFi.setSleep(false);
    if (hostname != nullptr)
    {
        WiFi.setHostname(hostname);
    }
    esp_wifi_set_ps(WIFI_PS_NONE);
    esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW_HT20);
    esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_11N);
    esp_wifi_set_max_tx_power(78);
}

inline void wifiPowerDownUp(const char* hostname)
{
    wifiPowerDown();
    delay(500);
    wifiPowerUp(hostname);
    delay(500);
}

// ============================================================================
// REMPLISSAGE WIFI INFO
// ============================================================================

inline void fillWifiInfo(WifiInfo& info,uint32_t connectionTimeMs = 0,uint32_t attempt = 0)
{
    info.connected = wifiIsConnected();
    info.connectionTimeMs = connectionTimeMs;
    info.attempt = attempt;

    if (!info.connected)
    {
        return;
    }

    copyText(info.ssid,     sizeof(info.ssid),     WiFi.SSID().c_str());
    copyText(info.ip,       sizeof(info.ip),       WiFi.localIP().toString().c_str());
    copyText(info.gateway,  sizeof(info.gateway),  WiFi.gatewayIP().toString().c_str());
    copyText(info.subnet,   sizeof(info.subnet),   WiFi.subnetMask().toString().c_str());
    copyText(info.dns,      sizeof(info.dns),      WiFi.dnsIP().toString().c_str());
    copyText(info.mac,      sizeof(info.mac),      WiFi.macAddress().c_str());
    copyText(info.bssid,    sizeof(info.bssid),    WiFi.BSSIDstr().c_str());
    copyText(info.hostname, sizeof(info.hostname), WiFi.getHostname());

    info.rssi = WiFi.RSSI();
    info.quality = wifiQualityFromRSSI(info.rssi);
    info.channel = WiFi.channel();
}

inline void printWifiInfo(const WifiInfo& info)
{
    if (!info.connected)
    {
        Serial.println(F("[WiFi].........Non connecte"));
        return;
    }

    Serial.printf("[WiFi].........Connecte a : %s\n", info.ssid);
    Serial.printf("[WiFi].........IP          : %s\n", info.ip);
    Serial.printf("[WiFi].........Gateway     : %s\n", info.gateway);
    Serial.printf("[WiFi].........DNS         : %s\n", info.dns);
    Serial.printf("[WiFi].........RSSI        : %ld dBm\n", static_cast<long>(info.rssi));
    Serial.printf("[WiFi].........Qualite     : %u %%\n", info.quality);
    Serial.printf("[WiFi].........Canal       : %u\n", info.channel);
    Serial.printf("[WiFi].........BSSID       : %s\n", info.bssid);
    Serial.printf("[WiFi].........MAC ESP32   : %s\n", info.mac);
    Serial.printf("[WiFi].........Hostname    : %s\n", info.hostname);
    Serial.printf("[WiFi].........Temps conn. : %lu ms\n",static_cast<unsigned long>(info.connectionTimeMs));
}

// ============================================================================
// SCAN DU MEILLEUR WIFI CONNU
// ============================================================================

template<size_t N>
inline int findBestKnownWifiIndex(const char* const (&ssids)[N])
{
    int bestIndex = -1;
    int32_t bestRssi = -1000;

    Serial.println(F("[WiFi].........Scan des reseaux"));

    int nbNetworks = WiFi.scanNetworks(false, true);

    if (nbNetworks <= 0)
    {
        Serial.println(F("[WiFi].........Aucun reseau detecte"));
        WiFi.scanDelete();
        return -1;
    }

    for (int scanIndex = 0; scanIndex < nbNetworks; scanIndex++)
    {
        String foundSsid = WiFi.SSID(scanIndex);
        int32_t foundRssi = WiFi.RSSI(scanIndex);

        for (size_t knownIndex = 0; knownIndex < N; knownIndex++)
        {
            if (foundSsid == ssids[knownIndex])
            {
                Serial.printf("[WiFi].........Reseau connu detecte : %s / %ld dBm\n",
                              ssids[knownIndex],
                              static_cast<long>(foundRssi));

                if (foundRssi > bestRssi)
                {
                    bestRssi = foundRssi;
                    bestIndex = static_cast<int>(knownIndex);
                }
            }
        }
    }

    WiFi.scanDelete();

    if (bestIndex >= 0)
    {
        Serial.printf("[WiFi].........Meilleur reseau connu : %s / %ld dBm\n",
                      ssids[bestIndex],
                      static_cast<long>(bestRssi));
    }
    else
    {
        Serial.println(F("[WiFi].........Aucun reseau connu visible"));
    }

    return bestIndex;
}

// ============================================================================
// CONNEXION WIFI MULTI-SSID
// ============================================================================

template<size_t N1, size_t N2>
inline bool wifiConnectAndCheck(const char* const (&ssids)[N1],
                                const char* const (&passwords)[N2],
                                WifiInfo& info,
                                int32_t maxAttempts,
                                const char* hostname,
                                uint32_t timeoutMs = 8000,
                                uint32_t retryDelayMs = 10000)
{
    static_assert(N1 == N2,
                  "Nombre de SSID different du nombre de mots de passe");

    static uint32_t attempt = 0;
    static uint32_t lastAttemptMs = 0;
    static bool hasLastAttempt = false;
    static bool isTrying = false;
    static uint32_t tryStartMs = 0;

    // ------------------------------------------------------------------------
    // Deja connecte
    // ------------------------------------------------------------------------

    if (wifiIsConnected())
    {
        fillWifiInfo(info, 0, attempt);

        attempt = 0;
        isTrying = false;
        hasLastAttempt = false;

        return true;
    }

    info.connected = false;

    // ------------------------------------------------------------------------
    // MODE BLOQUANT : maxAttempts == -1
    // ------------------------------------------------------------------------

    if (maxAttempts == -1)
    {
        while (!wifiIsConnected())
        {
            wifiPowerDownUp(hostname);

            int bestIndex = findBestKnownWifiIndex(ssids);

            if (bestIndex < 0)
            {
                Serial.println(F("[WiFi].........Aucun WiFi connu visible, nouveau scan dans 5 sec"));
                delay(5000);
                continue;
            }

            attempt++;

            Serial.printf("[WiFi].........Tentative bloquante %lu : %s\n",
                          static_cast<unsigned long>(attempt),
                          ssids[bestIndex]);

            uint32_t startMs = millis();

            WiFi.begin(ssids[bestIndex], passwords[bestIndex]);

            while (!wifiIsConnected() && millis() - startMs < timeoutMs)
            {
                delay(100);
            }

            if (wifiIsConnected())
            {
                uint32_t connectionTimeMs = millis() - startMs;

                fillWifiInfo(info, connectionTimeMs, attempt);
                printWifiInfo(info);

                attempt = 0;
                isTrying = false;
                hasLastAttempt = false;

                return true;
            }

            Serial.println(F("[WiFi].........Echec connexion au meilleur reseau"));
        }

        return true;
    }

    // ------------------------------------------------------------------------
    // MODE NON BLOQUANT : maxAttempts >= 0
    // ------------------------------------------------------------------------

    uint32_t now = millis();

    // Une tentative est deja en cours
    if (isTrying)
    {
        if (wifiIsConnected())
        {
            uint32_t connectionTimeMs = now - tryStartMs;

            fillWifiInfo(info, connectionTimeMs, attempt);
            printWifiInfo(info);

            attempt = 0;
            isTrying = false;
            hasLastAttempt = false;

            return true;
        }

        if (now - tryStartMs >= timeoutMs)
        {
            Serial.println(F("[WiFi].........Timeout tentative"));

            WiFi.disconnect(true);
            delay(100);

            isTrying = false;
            lastAttemptMs = now;
            hasLastAttempt = true;
        }

        return false;
    }

    // Respect du delai entre deux tentatives
    if (hasLastAttempt && now - lastAttemptMs < retryDelayMs)
    {
        return false;
    }

    // Nombre max de tentatives atteint
    if (maxAttempts > 0 && attempt >= static_cast<uint32_t>(maxAttempts))
    {
        Serial.println(F("[WiFi].........Echec connexion : nombre max atteint"));
        return false;
    }

    // Nouvelle tentative : scan puis connexion au meilleur SSID connu
    wifiPowerDownUp(hostname);

    int bestIndex = findBestKnownWifiIndex(ssids);

    if (bestIndex < 0)
    {
        Serial.println(F("[WiFi].........Aucun WiFi connu visible"));

        lastAttemptMs = now;
        hasLastAttempt = true;

        return false;
    }

    attempt++;

    Serial.printf("[WiFi].........Tentative non bloquante %lu : %s\n",
                  static_cast<unsigned long>(attempt),
                  ssids[bestIndex]);

    WiFi.begin(ssids[bestIndex], passwords[bestIndex]);

    tryStartMs = millis();
    isTrying = true;

    return false;
}