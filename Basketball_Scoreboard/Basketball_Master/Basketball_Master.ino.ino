
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// ---------------- WIFI SETTINGS ----------------
const char* AP_SSID = "Basketball-Counter";
const char* AP_PASSWORD = "12345678";

IPAddress localIP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

// ---------------- SERVER SETTINGS ----------------
WebServer server(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;

// ---------------- ULTRASONIC SENSOR ----------------
#define TRIG_PIN 5
#define ECHO_PIN 18

const float DETECT_DISTANCE = 7.0;

// ---------------- SCORE SETTINGS ----------------
int teamAScore = 0;
int teamBScore = 0;

// false: Sensor 1 = Team A, Sensor 2 = Team B
// true:  Sensor 1 = Team B, Sensor 2 = Team A
bool sidesSwapped = false;

// ---------------- CONNECTION STATUS ----------------
unsigned long lastSecondHeartbeat = 0;

bool secondESPOnline() {
  return (lastSecondHeartbeat != 0 &&
          millis() - lastSecondHeartbeat < 6000);
}

// ---------------- SENSOR READING ----------------
float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// ---------------- ADD GOAL ----------------
void addGoal(int device) {
  char team;

  if (device == 1) {
    team = sidesSwapped ? 'B' : 'A';
  } else {
    team = sidesSwapped ? 'A' : 'B';
  }

  if (team == 'A') {
    teamAScore++;
  } else {
    teamBScore++;
  }

  Serial.print("GOAL! Device ");
  Serial.print(device);
  Serial.print(" -> Team ");
  Serial.println(team);
}

// ---------------- SENSOR DETECTION ----------------
void checkLocalSensor() {
  static bool ballDetected = false;
  static int clearReadings = 0;

  float distance = readDistance();

  if (distance > 0 && distance <= DETECT_DISTANCE) {
    clearReadings = 0;

    if (!ballDetected) {
      ballDetected = true;
      addGoal(1);
    }
  } else {
    if (ballDetected) {
      clearReadings++;

      if (clearReadings >= 3) {
        ballDetected = false;
        clearReadings = 0;
      }
    }
  }
}

// ---------------- WEB DASHBOARD ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Basketball Scoreboard</title>

<style>
* {
  box-sizing: border-box;
}

body {
  margin: 0;
  padding: 20px;
  font-family: Arial, sans-serif;
  color: white;
  background: #07111f;
  text-align: center;
}

.container {
  max-width: 850px;
  margin: auto;
}

h1 {
  font-size: 28px;
  margin-bottom: 5px;
}

.subtitle {
  color: #9aabc0;
  margin-bottom: 25px;
}

.status {
  background: #14243a;
  border-radius: 12px;
  padding: 12px;
  margin-bottom: 20px;
  color: #d8e4f2;
}

.scoreboard {
  display: flex;
  gap: 15px;
  justify-content: center;
  flex-wrap: wrap;
}

.team {
  flex: 1;
  min-width: 240px;
  padding: 25px 15px;
  border-radius: 18px;
  background: #14243a;
  border: 1px solid #2a3d56;
}

.team-a {
  border-top: 5px solid #2695ff;
}

.team-b {
  border-top: 5px solid #ff9c36;
}

.team h2 {
  margin: 5px;
  font-size: 23px;
}

.score {
  font-size: 75px;
  font-weight: bold;
  margin: 15px 0;
}

.team-a .score {
  color: #48a9ff;
}

.team-b .score {
  color: #ffad55;
}

button {
  border: none;
  border-radius: 10px;
  padding: 13px 20px;
  font-size: 18px;
  font-weight: bold;
  cursor: pointer;
  margin: 5px;
}

.plus {
  background: #16a36a;
  color: white;
}

.minus {
  background: #d84b54;
  color: white;
}

.controls {
  margin-top: 25px;
}

.switch {
  background: #5268e8;
  color: white;
  padding: 15px 25px;
}

.reset {
  background: #d84b54;
  color: white;
  padding: 15px 25px;
}

.assignment {
  margin-top: 22px;
  padding: 15px;
  border-radius: 12px;
  background: #14243a;
  color: #c9d7e8;
  line-height: 1.8;
}

.footer {
  margin-top: 25px;
  color: #70849e;
  font-size: 12px;
}

button:active {
  transform: scale(0.96);
}
</style>
</head>

<body>
<div class="container">

<h1>🏀 BASKETBALL SCOREBOARD</h1>
<p class="subtitle">ESP32 Dual Sensor Scoring System</p>

<div class="status">
  Secondary ESP32:
  <strong id="connection">Checking...</strong>
</div>

<div class="scoreboard">

  <div class="team team-a">
    <h2>TEAM A</h2>
    <div class="score" id="scoreA">0</div>

    <button class="minus"
      onclick="adjust('A',-1)">−</button>

    <button class="plus"
      onclick="adjust('A',1)">+</button>
  </div>

  <div class="team team-b">
    <h2>TEAM B</h2>
    <div class="score" id="scoreB">0</div>

    <button class="minus"
      onclick="adjust('B',-1)">−</button>

    <button class="plus"
      onclick="adjust('B',1)">+</button>
  </div>

</div>

<div class="controls">
  <button class="switch" onclick="switchSides()">
    ⇄ SWITCH SIDES
  </button>

  <br>

  <button class="reset" onclick="resetMatch()">
    RESET MATCH
  </button>
</div>

<div class="assignment">
  <strong>SENSOR ASSIGNMENTS</strong>
  <div id="sensor1">ESP32 #1: Team A</div>
  <div id="sensor2">ESP32 #2: Team B</div>
</div>

<p class="footer">
  ESP32 Basketball Scoreboard | Local Wi-Fi Dashboard
</p>

</div>

<script>
async function updateDashboard() {
  try {
    const response = await fetch('/api/state');
    const data = await response.json();

    document.getElementById('scoreA').textContent = data.teamA;
    document.getElementById('scoreB').textContent = data.teamB;

    document.getElementById('connection').textContent =
      data.secondOnline ? 'ONLINE 🟢' : 'OFFLINE 🔴';

    document.getElementById('sensor1').textContent =
      'ESP32 #1: Team ' + data.sensor1;

    document.getElementById('sensor2').textContent =
      'ESP32 #2: Team ' + data.sensor2;

  } catch (error) {
    document.getElementById('connection').textContent =
      'CONNECTION ERROR';
  }
}

async function adjust(team, delta) {
  await fetch('/api/adjust?team=' + team + '&delta=' + delta);
  updateDashboard();
}

async function switchSides() {
  await fetch('/api/switch');
  updateDashboard();
}

async function resetMatch() {
  if (confirm('Are you sure you want to reset both scores?')) {
    await fetch('/api/reset');
    updateDashboard();
  }
}

setInterval(updateDashboard, 500);
updateDashboard();
</script>

</body>
</html>
)rawliteral";

// ---------------- API: SCORE STATE ----------------
void handleState() {
  String sensor1 = sidesSwapped ? "B" : "A";
  String sensor2 = sidesSwapped ? "A" : "B";

  String json = "{";
  json += "\"teamA\":" + String(teamAScore) + ",";
  json += "\"teamB\":" + String(teamBScore) + ",";
  json += "\"secondOnline\":";
  json += secondESPOnline() ? "true" : "false";
  json += ",";
  json += "\"sensor1\":\"" + sensor1 + "\",";
  json += "\"sensor2\":\"" + sensor2 + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- API: SECOND ESP32 GOAL ----------------
void handleGoal() {
  int device = server.arg("device").toInt();

  if (device != 2) {
    server.send(400, "text/plain", "Invalid device");
    return;
  }

  addGoal(2);
  lastSecondHeartbeat = millis();

  server.send(200, "text/plain", "GOAL RECEIVED");
}

// ---------------- API: HEARTBEAT ----------------
void handleHeartbeat() {
  lastSecondHeartbeat = millis();
  server.send(200, "text/plain", "ONLINE");
}

// ---------------- API: MANUAL SCORE ----------------
void handleAdjust() {
  String team = server.arg("team");
  int delta = server.arg("delta").toInt();

  if (delta != 1 && delta != -1) {
    server.send(400, "text/plain", "Invalid adjustment");
    return;
  }

  if (team == "A") {
    teamAScore += delta;
    if (teamAScore < 0) teamAScore = 0;
  } else if (team == "B") {
    teamBScore += delta;
    if (teamBScore < 0) teamBScore = 0;
  } else {
    server.send(400, "text/plain", "Invalid team");
    return;
  }

  server.send(200, "text/plain", "UPDATED");
}

// ---------------- API: SWITCH SIDES ----------------
void handleSwitch() {
  sidesSwapped = !sidesSwapped;

  Serial.println("TEAM SIDES SWITCHED");

  server.send(200, "text/plain", "SIDES SWITCHED");
}

// ---------------- API: RESET ----------------
void handleReset() {
  teamAScore = 0;
  teamBScore = 0;

  Serial.println("MATCH RESET");

  server.send(200, "text/plain", "RESET COMPLETE");
}

// ---------------- NOT FOUND ----------------
void handleNotFound() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(localIP, gateway, subnet);

  WiFi.softAP(AP_SSID, AP_PASSWORD);

  dnsServer.start(DNS_PORT, "*", localIP);

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", webpage);
  });

  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/goal", HTTP_GET, handleGoal);
  server.on("/api/heartbeat", HTTP_GET, handleHeartbeat);
  server.on("/api/adjust", HTTP_GET, handleAdjust);
  server.on("/api/switch", HTTP_GET, handleSwitch);
  server.on("/api/reset", HTTP_GET, handleReset);

  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println();
  Serial.println("MASTER ESP32 STARTED");
  Serial.print("Wi-Fi Name: ");
  Serial.println(AP_SSID);
  Serial.print("Dashboard: http://");
  Serial.println(WiFi.softAPIP());
}

// ---------------- MAIN LOOP ----------------
void loop() {
  dnsServer.processNextRequest();
  server.handleClient();

  checkLocalSensor();

  delay(60);
}

