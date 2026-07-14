#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include "credentials.h"
#include "remote_page.h"

const int IR_LED_PIN = 5;
const int WIFI_LED_PIN = 6;
const int COMMAND_LED_PIN = 7;

unsigned long lastReconnectAttempt = 0;
const long reconnectInterval = 2000;
bool mdnsStarted = false;

const uint32_t POWER = 0x01FE807F;
const uint32_t MODE = 0x01FE609F;
const uint32_t NIGHT = 0x01FEA05F;
const uint32_t BRIGHTER = 0x01FE48B7;
const uint32_t DIMMER = 0x01FE7887;
const uint32_t WARMER = 0x01FEC03F;
const uint32_t COLDER = 0x01FE40BF;

WebServer server(80);
IRsend irsend(IR_LED_PIN);

void sendIRCommand(uint32_t code) {
  digitalWrite(COMMAND_LED_PIN, HIGH);
  irsend.sendNEC(code, 32, 2);
  server.send(204); 
  delay(150);
  digitalWrite(COMMAND_LED_PIN, LOW);
}

void handlePower()      { sendIRCommand(POWER); }
void handleMode()       { sendIRCommand(MODE); }
void handleBrighter()   { sendIRCommand(BRIGHTER); }
void handleDimmer()     { sendIRCommand(DIMMER); }
void handleWarmer()     { sendIRCommand(WARMER); }
void handleColder()     { sendIRCommand(COLDER); }
void handleNightMode()  { sendIRCommand(NIGHT); }

void handleRoot() {
  server.send_P(200, "text/html", REMOTE_PAGE_HTML);
}

void handlePing() {
  server.send(204);
}

void handleNotFound() {
  server.send(404, "text/plain", "404: Not Found");
}

void setup() {
  pinMode(WIFI_LED_PIN, OUTPUT);
  pinMode(COMMAND_LED_PIN, OUTPUT);
  digitalWrite(WIFI_LED_PIN, LOW);
  digitalWrite(COMMAND_LED_PIN, LOW);

  WiFi.mode(WIFI_STA);

  irsend.begin();

  server.on("/", HTTP_GET, handleRoot);

  server.on("/ping", HTTP_GET, handlePing);

  server.on("/power",    HTTP_GET, handlePower);
  server.on("/mode",     HTTP_GET, handleMode);
  server.on("/brighter", HTTP_GET, handleBrighter);
  server.on("/dimmer",   HTTP_GET, handleDimmer);
  server.on("/warmer",   HTTP_GET, handleWarmer);
  server.on("/colder",   HTTP_GET, handleColder);
  server.on("/night",    HTTP_GET, handleNightMode);
  
  server.onNotFound(handleNotFound);

  server.begin();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(WIFI_LED_PIN, HIGH);
    if (!mdnsStarted) {
      if (MDNS.begin("light-ir")) {
        MDNS.addService("http", "tcp", 80);
        mdnsStarted = true;
      }
    }
    server.handleClient();
  } else {
    if (mdnsStarted) {
      MDNS.end();
      mdnsStarted = false;
    }
    if (millis() % 1000 < 500) {
      digitalWrite(WIFI_LED_PIN, HIGH);
    } else {
      digitalWrite(WIFI_LED_PIN, LOW);
    }
    if (millis() - lastReconnectAttempt > reconnectInterval) {
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
      lastReconnectAttempt = millis();
    }
  }
}
