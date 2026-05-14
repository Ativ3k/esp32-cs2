#include "web.h"

#include <ArduinoJson.h>
#include <WebServer.h>

#include "display/display.h"

WebServer server(80);

void handlePlaying(JsonDocument doc) {
    const char* playerName = doc["player"]["name"];
    const char* steamId = doc["player"]["steamid"];
    display.showStatus("Playing", playerName, steamId);
}

void handleInMenu(JsonDocument doc) {
    const char* playerName = doc["player"]["name"];
    const char* steamId = doc["player"]["steamid"];
    display.showStatus("In menu", playerName, steamId);
}

void handlePushStats() {
    String body = server.arg("plain");

    Serial.println("=== POST DATA ===");
    Serial.println(body);
    Serial.println("=================");

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, body);
    const char* activity = doc["player"]["activity"];
    if (strcmp(activity, "menu") == 0) {
        handleInMenu(doc);
    } else if (strcmp(activity, "playing") == 0) {
        handlePlaying(doc);
    }

    Serial.println(strcmp(activity, "playing") == 0);
    server.send(200, "text/plain", "OK");
}

void handle404() {
    server.send(404, "text/plain", "Not found");
}

void webInit() {
    server.on("/push-stats", HTTP_POST, handlePushStats);
    server.begin();

    server.onNotFound(handle404);

    Serial.println("HTTP server started");
}

void webLoop() {
    server.handleClient();
}
