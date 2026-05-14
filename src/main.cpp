#include <Arduino.h>

#include "display/display.h"
#include "web/web.h"
#include "wifi/wifi.h"

Display display;

void setup() {
    Serial.begin(115200);
    display.initDisplay();
    delay(500);

    Serial.println("BOOT");
    display.showStatus("Booting...");
    delay(250);

    display.showStatus("Checking wifi...");
    delay(250);

    setupWifi();

    delay(3000);
    Serial.println("Starting web server...");
    webInit();
}
void loop() {
    webLoop();
}
