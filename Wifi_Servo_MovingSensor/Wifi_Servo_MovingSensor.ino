#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// WiFi settings
const char* ssid = "Win";
const char* password = "16082002";

// Pin definitions
const int SERVO_PIN = 2;       // D4
int InfraredPin = D5;
int val = 0;

// Global variables
int lineValue = 0;

// Initialize objects
ESP8266WebServer server(80);
Servo servo;

// HTML page for LINE sensor and servo control
const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>Moving Sensor and Servo Control</title>
</head>
<body>
  <div>Moving Sensor Value: <h1 id="lineValue">0</h1></div>
  <button onclick="servoControl(0)">Turn Servo to 0 degrees</button>
  <button onclick="servoControl(30)">Turn Servo to 30 degrees</button>
  <button onclick="servoControl(90)">Turn Servo to 90 degrees</button>
  <button onclick="servoControl(180)">Turn Servo to 180 degrees</button>

  <script>
    function updateLineValue(value) {
      document.getElementById("lineValue").innerHTML = value;
    }

    function servoControl(angle) {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/servo?angle=" + angle, true);
      xhr.send();
    }

    function updateValues() {
      var xhr = new XMLHttpRequest();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          var values = this.responseText.split(",");
          updateLineValue(values[0]);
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
  val = digitalRead(InfraredPin);
  Serial.println(val);
  if(digitalRead(InfraredPin) == HIGH){
    Serial.println("anything moved in!");
  }
  else{
    Serial.println("nothing happens");
  }
  delay(1000);
  server.send(200, "text/html", String(val));
}

void handleServo() {
  if (server.hasArg("angle")) {
    int angle = server.arg("angle").toInt();
    servo.write(angle);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Bad Request");
  }
}

void setup() {
  Serial.begin(9600);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  // Initialize servo
  servo.attach(SERVO_PIN);

  // Initialize web server
  server.on("/", handleRoot);
  server.on("/values", handleValues);
  server.on("/servo", handleServo);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

}
