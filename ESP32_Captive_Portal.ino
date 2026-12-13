
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>


const char* apName = "ESP32-Portal";
const char* apPassword = "12345678";


DNSServer dnsServer;
WebServer server(80);

const byte DNS_PORT = 53;


const int LED_PIN = 2;


bool ledState = false;


String webpage() {

  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>ESP32 Control Panel</title>

    <style>
      body {
        font-family: Arial;
        text-align: center;
        background: #101827;
        color: white;
        padding: 30px;
      }

      .box {
        background: #1e293b;
        padding: 25px;
        border-radius: 15px;
        max-width: 350px;
        margin: auto;
      }

      button {
        padding: 15px 35px;
        border: none;
        border-radius: 10px;
        font-size: 18px;
        margin: 10px;
        cursor: pointer;
      }

      .on {
        background: #22c55e;
      }

      .off {
        background: #ef4444;
        color: white;
      }
    </style>
  </head>

  <body>

    <div class="box">

      <h1>ESP32 Portal</h1>

      <h3>Smart Control Panel</h3>

      <p>LED Status: %STATUS%</p>

      <a href="/on">
        <button class="on">LED ON</button>
      </a>

      <a href="/off">
        <button class="off">LED OFF</button>
      </a>

    </div>

  </body>
  </html>
  )rawliteral";

  if (ledState) {
    html.replace("%STATUS%", "ON");
  } else {
    html.replace("%STATUS%", "OFF");
  }

  return html;
}


void handleRoot() {
  server.send(200, "text/html", webpage());
}


void handleOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH);

  server.sendHeader("Location", "/");
  server.send(303);
}


void handleOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW);

  server.sendHeader("Location", "/");
  server.send(303);
}

void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/");
  server.send(302);
}

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);


  WiFi.mode(WIFI_AP);

  WiFi.softAP(apName, apPassword);


  IPAddress IP = WiFi.softAPIP();

  Serial.println();
  Serial.println("ESP32 Captive Portal Started");
  Serial.print("WiFi Name: ");
  Serial.println(apName);

  Serial.print("IP Address: ");
  Serial.println(IP);

  dnsServer.start(
    DNS_PORT,
    "*",
    IP
  );


  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println("Web Server Started");
}

void loop() {

  dnsServer.processNextRequest();

  server.handleClient();

}

