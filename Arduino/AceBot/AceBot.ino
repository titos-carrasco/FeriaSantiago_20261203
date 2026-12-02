/*
  https://acebott.com/product/acebott-qd021-bionic-biped-robot-kit-for-arduino-esp32-electronic-toy-programming/
  Product Tutorial - No funciona (Enlish) con última versión de ESP32

  Board ESP32 v3.3.1 OK --> sobre efunciona lento
  Library ESP32Servo v3.2.1 OK


*/
#define WIFI_SSID "ssid"
#define WIFI_PASS "pass"
#define ROBOT_NAME "acebot"
#define ROBOT_PORT 1963

#include <WiFi.h>
#include <ESPmDNS.h>
WiFiServer tcpServer(ROBOT_PORT);

#include "AceBot.h"
AceBot robot;

bool connected = false;

void setup() {
  Serial.begin(115200);
  Serial.flush();

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  robot.begin();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (connected) {
      tcpServer.end();
      MDNS.end();
      connected = false;
    }
    delay(500);
    return;
  } else if (!connected) {
    Serial.println(WiFi.localIP());
    Serial.flush();

    if (MDNS.begin(ROBOT_NAME))
      MDNS.addService("tcp", "tcp", ROBOT_PORT);
    tcpServer.begin();
    connected = true;
  }

  // vemos si tenemos algun cliente
  WiFiClient client = tcpServer.accept();
  if (!client) return;
  client.setNoDelay(true);

  while (WiFi.status() == WL_CONNECTED && client.connected()) {
    if (client.available() > 0) {
      String message = client.readStringUntil('\r');
      message.trim();

      uint8_t steps = 1;
      if (message.length() == 5) {
        char c = message.charAt(4);
        if (c >= '2' && c <= '9')
          steps = c - '0';
        else steps = 1;
        message.remove(4);
      }

      if (message == "STOP") {
        robot.stop();
        client.print("OK\r");
      } else if (message == "FORW") {
        robot.forward(steps);
        client.print("OK\r");
      } else if (message == "BACK") {
        robot.backward(steps);
        client.print("OK\r");
      } else if (message == "LEFT") {
        robot.leftward(steps);
        client.print("OK\r");
      } else if (message == "RIGH") {
        robot.rightward(steps);
        client.print("OK\r");
      } else if (message == "LTIL") {
        robot.leftTilt();
        client.print("OK\r");
      } else if (message == "RTIL") {
        robot.rightTilt();
        client.print("OK\r");
      } else {
        client.print("ERR\r");
      }
      client.flush();
    }
    delay(5);
  }
  client.stop();
}
