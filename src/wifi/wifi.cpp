#include <ESPmDNS.h>
#include <Preferences.h>
#include <WiFi.h>
#include <WiFiManager.h>

#include "../display/display.h"

static constexpr char AP_SSID[] = "esp32-cs2-setup";
static constexpr char MDNS_NAME[] = "esp32-cs2";

static Preferences prefs;
static Display display;

String mdnsUrl = "http://" + String(MDNS_NAME) + ".local";

void displayWifiStatus() {
    char ipStr[32];
    snprintf(ipStr, sizeof(ipStr), "WIFI: %s", WiFi.localIP().toString().c_str());
    char rssiStr[32];
    snprintf(rssiStr, sizeof(rssiStr), "RSSI: %d", WiFi.RSSI());
    display.showStatus(ipStr, WiFi.SSID().c_str(), rssiStr, mdnsUrl.c_str());
}

void setupWifi() {
    prefs.begin("wifi");
    String ssid = prefs.getString("ssid", "");
    String pass = prefs.getString("pass", "");

    if (ssid.length() > 0) {
        display.showStatus("Connecting to:", ssid.c_str());

        WiFi.begin(ssid.c_str(), pass.c_str());

        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 8000) {
            delay(200);
        }

        if (WiFi.status() == WL_CONNECTED) {
            if (MDNS.begin(MDNS_NAME)) {
                displayWifiStatus();
            } else {
                display.showStatus("mDNS failed.", "Restarting...");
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
            display.showStatus("AP MODE", AP_SSID, apIp, mdnsUrl.c_str());
        });

        bool res = wm.autoConnect(AP_SSID);

        if (!res) {
            display.showStatus("WiFi FAIL", "Restarting...");
            delay(2000);
            ESP.restart();
        }
        prefs.putString("ssid", WiFi.SSID());
        prefs.putString("pass", WiFi.psk());

        if (MDNS.begin(MDNS_NAME)) {
            displayWifiStatus();
            delay(2000);
        } else {
            display.showStatus("mDNS failed.", "Restarting...");
            delay(2000);
            ESP.restart();
        }
    }

    prefs.end();
}
