
#include <WiFi.h>
#include <HTTPClient.h>

// ---------------- WIFI SETTINGS ----------------
const char* WIFI_SSID = "Basketball-Counter";
const char* WIFI_PASSWORD = "12345678";

// Master ESP32 IP address
const char* MASTER_URL = "http://192.168.4.1";

// ---------------- ULTRASONIC SENSOR ----------------
#define TRIG_PIN 5
#define ECHO_PIN 18

const float DETECT_DISTANCE = 7.0;

// ---------------- CONNECTION SETTINGS ----------------
unsigned long lastWiFiAttempt = 0;
unsigned long lastHeartbeat = 0;

const unsigned long WIFI_RETRY_INTERVAL = 5000;
const unsigned long HEARTBEAT_INTERVAL = 2000;

// ---------------- GOAL QUEUE ----------------
unsigned int pendingGoals = 0;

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

// ---------------- SENSOR DETECTION ----------------
void checkSensor() {
  static bool ballDetected = false;
  static int clearReadings = 0;

  float distance = readDistance();

  if (distance > 0 && distance <= DETECT_DISTANCE) {
    clearReadings = 0;

    if (!ballDetected) {
      ballDetected = true;

      if (pendingGoals < 1000) {
        pendingGoals++;
      }

      Serial.println("GOAL DETECTED!");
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

// ---------------- WIFI CONNECTION ----------------
void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    return;
  }

  if (millis() - lastWiFiAttempt < WIFI_RETRY_INTERVAL) {
    return;
  }

  lastWiFiAttempt = millis();

  Serial.println("Connecting to Master ESP32...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

// ---------------- SEND GOAL ----------------
void sendGoal() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (pendingGoals == 0) {
    return;
  }

  HTTPClient http;

  String url = String(MASTER_URL) + "/api/goal?device=2";

  http.setTimeout(2000);

  if (http.begin(url)) {
    int responseCode = http.GET();

    if (responseCode == 200) {
      pendingGoals--;

      Serial.println("Goal sent to Master successfully.");
      Serial.print("Goals waiting: ");
      Serial.println(pendingGoals);
    } else {
      Serial.print("Goal sending failed. HTTP: ");
      Serial.println(responseCode);
    }

    http.end();
  }
}

// ---------------- SEND HEARTBEAT ----------------
void sendHeartbeat() {
  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (millis() - lastHeartbeat < HEARTBEAT_INTERVAL) {
    return;
  }

  lastHeartbeat = millis();

  HTTPClient http;

  String url = String(MASTER_URL) + "/api/heartbeat";

  http.setTimeout(1500);

  if (http.begin(url)) {
    int responseCode = http.GET();

    if (responseCode == 200) {
      Serial.println("Master connection: ONLINE");
    } else {
      Serial.println("Heartbeat failed.");
    }

    http.end();
  }
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.println();
  Serial.println("SECONDARY ESP32 STARTED");
  Serial.println("Connecting to Basketball-Counter...");
}

// ---------------- MAIN LOOP ----------------
void loop() {
  connectWiFi();

  checkSensor();

  sendGoal();

  sendHeartbeat();

  delay(60);
}
