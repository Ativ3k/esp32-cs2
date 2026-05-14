#pragma once

class Display {
   public:
    void showStatus(const char* l1, const char* l2 = "", const char* l3 = "", const char* l4 = "", const char* l5 = "");
    void initDisplay();
};

extern Display display;
