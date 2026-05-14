#include "web.h"

#include <ArduinoJson.h>
#include <WebServer.h>

#include "../globals.h"

WebServer server(80);

void handlePlaying(JsonDocument doc) {
    u8g2.clearBuffer();

    const char* text = "Playing";
    int wText = u8g2.getStrWidth(text);
    int x = (128 - wText) / 2;
    u8g2.drawStr(x, 6, text);

    const char* mapName = doc["map"]["name"] | "????";
    const char* playerTeam = doc["player"]["team"] | "??";
    bool playerIsCt = strcmp(playerTeam, "CT") == 0;
    int ctScore = doc["map"]["team_ct"]["score"] | 0;
    int tScore = doc["map"]["team_t"]["score"] | 0;

    char gameScore[32];
    if (playerIsCt) {
        snprintf(gameScore, sizeof(gameScore), ">> %d - %s - %d", ctScore, mapName, tScore);
    } else {
        snprintf(gameScore, sizeof(gameScore), "%d - %s - %d <<", ctScore, mapName, tScore);
    }
    int wGameScore = u8g2.getStrWidth(gameScore);
    int xGameScore = (128 - wGameScore) / 2;
    u8g2.drawStr(xGameScore, 18, gameScore);

    const char* playerName = doc["player"]["name"];
    char playerNameStr[32];
    snprintf(playerNameStr, sizeof(playerNameStr), "%.15s", playerName);
    u8g2.drawStr(0, 30, playerNameStr);

    int playerHP = doc["player"]["state"]["health"] | 0;
    int playerArmor = doc["player"]["state"]["armor"] | 0;
    char playerStateStr[32];
    snprintf(playerStateStr, sizeof(playerStateStr), "HP: %d | Armor: %d", playerHP, playerArmor);
    u8g2.drawStr(0, 42, playerStateStr);

    int kills = doc["player"]["match_stats"]["kills"] | 0;
    int assists = doc["player"]["match_stats"]["assists"] | 0;
    int deaths = doc["player"]["match_stats"]["deaths"] | 0;
    char playerStatsStr[32];
    snprintf(playerStatsStr, sizeof(playerStatsStr), "K/D/A: %d/%d/%d", kills, assists, deaths);
    u8g2.drawStr(0, 54, playerStatsStr);
    u8g2.sendBuffer();
}

void handleInMenu(JsonDocument doc) {
    u8g2.clearBuffer();

    const char* text = "In menu";
    int width = u8g2.getStrWidth(text);
    int x = (128 - width) / 2;
    u8g2.drawStr(x, 6, text);

    const char* playerName = doc["player"]["name"];
    u8g2.drawStr(0, 18, playerName);

    const char* steamId = doc["player"]["steamid"];
    u8g2.drawStr(0, 30, steamId);

    u8g2.sendBuffer();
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
