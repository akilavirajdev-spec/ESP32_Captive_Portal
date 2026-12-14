

#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

const char* apName = "Basketball-Counter";
const char* apPassword = "12345678";


DNSServer dnsServer;
WebServer server(80);

const byte DNS_PORT = 53;

const int TRIG_PIN = 5;
const int ECHO_PIN = 18;


const float DETECT_DISTANCE = 7.0;


unsigned long goalCount = 0;


bool ballDetected = false;


int clearReadings = 0;
const int REQUIRED_CLEAR_READINGS = 3;


unsigned long lastSensorRead = 0;

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);


  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}



String webpage() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Basketball Counter</title>

<style>

body {
  font-family: Arial;
  text-align: center;
  background: #101827;
  color: white;
  padding: 20px;
}

.box {
  background: #1e293b;
  padding: 30px;
  border-radius: 20px;
  max-width: 350px;
  margin: 50px auto;
}

h1 {
  color: #f97316;
}

.count {
  font-size: 80px;
  font-weight: bold;
  color: #22c55e;
  margin: 25px;
}

button {
  padding: 15px 35px;
  border: none;
  border-radius: 10px;
  font-size: 18px;
  cursor: pointer;
  margin: 10px;
}

.reset {
  background: #ef4444;
  color: white;
}

.status {
  color: #94a3b8;
}

</style>

</head>

<body>

<div class="box">

<h1>🏀 Basketball Counter</h1>

<h3>TOTAL GOALS</h3>

<div class="count" id="goalCount">0</div>

<p class="status" id="status">
Waiting for Basketball...
</p>

<button class="reset" onclick="resetCount()">
RESET
</button>

</div>

<script>

function updateCount() {

  fetch('/count')
  .then(response => response.json())
  .then(data => {

    document.getElementById("goalCount").innerText =
      data.count;

    document.getElementById("status").innerText =
      data.status;

  });

}

function resetCount() {

  if (confirm("Reset Goal Counter?")) {

    fetch('/reset')
    .then(response => response.json())
    .then(data => {

      document.getElementById("goalCount").innerText =
        data.count;

      document.getElementById("status").innerText =
        data.status;

    });

  }

}

setInterval(updateCount, 500);

updateCount();

</script>

</body>
</html>
)rawliteral";

  return html;
}




void handleRoot() {

  server.send(200, "text/html", webpage());

}


void handleCount() {

  String statusText = ballDetected ?
    "Basketball Detected!" :
    "Waiting for Basketball...";

  String json = "{\"count\":" +
                String(goalCount) +
                ",\"status\":\"" +
                statusText + "\"}";

  server.send(200, "application/json", json);

}



void handleReset() {

  goalCount = 0;

  ballDetected = false;
  clearReadings = 0;

  server.send(
    200,
    "application/json",
    "{\"count\":0,\"status\":\"Counter Reset\"}"
  );

  Serial.println("Counter Reset!");
}


void handleNotFound() {

  server.sendHeader(
    "Location",
    "http://192.168.4.1/"
  );

  server.send(302, "text/plain", "");

}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  WiFi.mode(WIFI_AP);

  WiFi.softAP(apName, apPassword);

  IPAddress IP = WiFi.softAPIP();

  Serial.println();
  Serial.println("Basketball Counter Started");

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

  server.on("/count", HTTP_GET, handleCount);

  server.on("/reset", HTTP_GET, handleReset);

  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println("Web Server Started");
}


void loop() {

  dnsServer.processNextRequest();

  server.handleClient();

  if (millis() - lastSensorRead >= 60) {

    lastSensorRead = millis();

    float distance = getDistance();

    Serial.print("Distance: ");

    if (distance < 0) {
      Serial.println("No Echo");
    } else {
      Serial.print(distance);
      Serial.println(" cm");
    }

    if (!ballDetected && distance > 0 &&
        distance <= DETECT_DISTANCE) {

      ballDetected = true;

      clearReadings = 0;

      Serial.println("BALL DETECTED!");
    }


    else if (ballDetected) {


      if (distance < 0 || distance > DETECT_DISTANCE) {

        clearReadings++;

      } else {

    
        clearReadings = 0;

      }

      if (clearReadings >= REQUIRED_CLEAR_READINGS) {

        goalCount++;

        ballDetected = false;

        clearReadings = 0;

        Serial.println("---------------------");
        Serial.println("GOAL +1!");

        Serial.print("TOTAL GOALS: ");
        Serial.println(goalCount);

        Serial.println("----------------------");
      }

    }

  }

}