#include <ESPmDNS.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiManager.h>

#include "../globals.h"

static constexpr char AP_SSID[] = "esp32-cs2-setup";
static constexpr char MDNS_NAME[] = "esp32-cs2";

static Preferences prefs;

String mdnsUrl = "http://" + String(MDNS_NAME) + ".local";

void displayWifiStatus() {
    u8g2.clearBuffer();
    char ipStr[32];
    snprintf(ipStr, sizeof(ipStr), "WIFI: %s", WiFi.localIP().toString().c_str());
    char rssiStr[32];
    snprintf(rssiStr, sizeof(rssiStr), "RSSI: %d", WiFi.RSSI());
    u8g2.drawStr(0, 6, ipStr);
    u8g2.drawStr(0, 18, WiFi.SSID().c_str());
    u8g2.drawStr(0, 30, rssiStr);
    u8g2.drawStr(0, 42, mdnsUrl.c_str());
}

void setupWifi() {
    prefs.begin("wifi");
    String ssid = prefs.getString("ssid", "");
    String pass = prefs.getString("pass", "");

    if (ssid.length() > 0) {
        u8g2.clearBuffer();
        u8g2.drawStr(0, 6, "Connecting to:");
        u8g2.drawStr(0, 18, ssid.c_str());
        u8g2.sendBuffer();

        WiFi.begin(ssid.c_str(), pass.c_str());

        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
            delay(200);
        }

        if (WiFi.status() == WL_CONNECTED) {
            if (MDNS.begin(MDNS_NAME)) {
                displayWifiStatus();
            } else {
                u8g2.clearBuffer();
                u8g2.drawStr(0, 6, "mDNS failed.");
                u8g2.drawStr(0, 18, "Restarting...");
                u8g2.sendBuffer();
                delay(2000);
                ESP.restart();
            }
        }
    } else {
        WiFiManager wm;
        wm.setConfigPortalTimeout(120);

        wm.setAPCallback([](WiFiManager* wm) {
            char apIp[32];
            snprintf(apIp, sizeof(apIp), "IP: %s", WiFi.softAPIP().toString().c_str());
            u8g2.clearBuffer();
            u8g2.drawStr(0, 6, "AP MODE");
            u8g2.drawStr(0, 18, AP_SSID);
            u8g2.drawStr(0, 30, apIp);
            u8g2.drawStr(0, 42, mdnsUrl.c_str());
            u8g2.sendBuffer();
        });

        bool res = wm.autoConnect(AP_SSID);

        if (!res) {
            u8g2.clearBuffer();
            u8g2.drawStr(0, 6, "WiFi FAIL");
            u8g2.drawStr(0, 18, "Restarting...");
            u8g2.sendBuffer();
            delay(2000);
            ESP.restart();
        }
        prefs.putString("ssid", WiFi.SSID());
        prefs.putString("pass", WiFi.psk());

        if (MDNS.begin(MDNS_NAME)) {
            displayWifiStatus();
            delay(2000);
        } else {
            u8g2.clearBuffer();
            u8g2.drawStr(0, 6, "mDNS failed.");
            u8g2.drawStr(0, 18, "Restarting...");
            u8g2.sendBuffer();
            delay(2000);
            ESP.restart();
        }
    }

    prefs.end();
}
