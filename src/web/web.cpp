#include "web.h"

#include <WebServer.h>

WebServer server(80);

void handlePushStats() {
    String body = server.arg("plain");

    Serial.println("=== POST DATA ===");
    Serial.println(body);
    Serial.println("=================");

    server.send(200, "text/plain", "OK");
}

void webInit() {
    server.on("/push-stats", HTTP_POST, handlePushStats);
    server.begin();

    Serial.println("HTTP server started");
}

void webLoop() {
    server.handleClient();
}
