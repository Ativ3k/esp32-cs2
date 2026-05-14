#include <Arduino.h>
#include <Wire.h>

#include "globals.h"
#include "web/web.h"
#include "wifi/wifi.h"

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

#define WIRE_SDA 8
#define WIRE_SCL 9

void setup() {
    Serial.begin(115200);
    Wire.begin(WIRE_SDA, WIRE_SCL);
    u8g2.setFont(u8g2_font_5x8_tf);
    u8g2.begin();
    delay(250);

    Serial.println("BOOT");
    u8g2.drawStr(0, 6, "Booting...");
    u8g2.sendBuffer();
    delay(200);

    u8g2.drawStr(0, 18, "Connecting to WiFi...");
    u8g2.sendBuffer();
    delay(200);

    setupWifi();

    delay(2000);
    Serial.println("Starting web server...");
    webInit();
}
void loop() {
    webLoop();
}
