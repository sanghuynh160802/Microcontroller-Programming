#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>

// Wi-Fi settings
const char* ssid = "Win";
const char* password = "16082002";

// Pin definitions
const int INPUT_1_PIN = 3;        // D3
const int INPUT_2_PIN = 2;        // D4
const int ENABLE_PIN = 5;         // D1
const int LIGHT_SENSOR_PIN = A0;  // A0

// Global variables
int lightValue = 0;

// Initialize objects
ESP8266WebServer server(80);

// HTML page for DC motor control and LIGHT sensor values
const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>DC Motor Control and LIGHT Sensor</title>
</head>
<body>
  <h2>DC Motor Control</h2>
  <button onclick="turnOnForward()">Turn on DC with Forward</button>
  <button onclick="turnOnBackward()">Turn on DC with Backward</button>
  <button onclick="turnOff()">Turn off DC</button>
  
  <h2>LIGHT Sensor Value</h2>
  <div>Light value: <span id="lightValue">0</span></div>

  <script>
    function updateLightValue(value) {
      document.getElementById("lightValue").innerText = value;
    }

    function turnOnForward() {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/on30", true);
      xhr.send();
    }

    function turnOnBackward() {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/on90", true);
      xhr.send();
    }

    function turnOff() {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/on180", true);
      xhr.send();
    }

    function updateValues() {
      var xhr = new XMLHttpRequest();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          updateLightValue(this.responseText);
        }
      };
      xhr.open("GET", "/values", true);
      xhr.send();
    }

    setInterval(updateValues, 1000);
  </script>
</body>
</html>
)=====";

void handleRoot() {
  server.send(200, "text/html", MAIN_page);
}

void handleValues() {
  String values = String(lightValue);
  server.send(200, "text/plain", values);
}

void handleOn30() {
  analogWrite(ENABLE_PIN, 255);
  digitalWrite(INPUT_1_PIN, HIGH);
  digitalWrite(INPUT_2_PIN, LOW);
  server.send(200, "text/plain", "OK");
}

void handleOn90() {
  analogWrite(ENABLE_PIN, 255);
  digitalWrite(INPUT_1_PIN, LOW);
  digitalWrite(INPUT_2_PIN, HIGH);
  server.send(200, "text/plain", "OK");
}

void handleOn180() {
  digitalWrite(INPUT_1_PIN, LOW);
  digitalWrite(INPUT_2_PIN, LOW);
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(9600);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  // Set pin modes
  pinMode(INPUT_1_PIN, OUTPUT);
  pinMode(INPUT_2_PIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(LIGHT_SENSOR_PIN, INPUT);

  // Initialize motor control
  digitalWrite(INPUT_1_PIN, LOW);
  digitalWrite(INPUT_2_PIN, LOW);

  // Register web server handlers
  server.on("/", handleRoot);
  server.on("/values", handleValues);
  server.on("/on30", handleOn30);
  server.on("/on90", handleOn90);
  server.on("/on180", handleOn180);

  // Start the server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

  // Read LIGHT sensor value
  lightValue = analogRead(LIGHT_SENSOR_PIN);
  delay(20);
}
