#include "display.h"

#include <U8g2lib.h>
#include <WiFi.h>
#include <Wire.h>

#define WIRE_SDA 8
#define WIRE_SCL 9

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0);

void Display::showStatus(const char* l1, const char* l2, const char* l3, const char* l4, const char* l5) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_5x8_tf);

    if (l1)
        u8g2.drawStr(0, 6, l1);
    if (l2)
        u8g2.drawStr(0, 18, l2);
    if (l3)
        u8g2.drawStr(0, 30, l3);
    if (l4)
        u8g2.drawStr(0, 42, l4);
    if (l5)
        u8g2.drawStr(0, 54, l5);

    u8g2.sendBuffer();
}

void Display::initDisplay() {
    Wire.begin(WIRE_SDA, WIRE_SCL);
    u8g2.begin();
}
