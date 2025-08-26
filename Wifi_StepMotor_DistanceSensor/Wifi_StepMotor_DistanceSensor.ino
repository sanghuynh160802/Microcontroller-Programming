#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Stepper.h>

#define IN1 16
#define IN2 5
#define IN3 4
#define IN4 2

int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Win";
const char* password = "16082002";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

const int trigPin = 14; //D5
const int echoPin = 12; //D6
unsigned long duration;
int distance;

const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>Control Stepper Motor & Read Distance Sensor</title>
</head>
<body>
  <div>Control Stepper Motor</div>
  <p>
    <a href="/on30">Turn on Step motor with Forward</a><br>
    <a href="/on90">Turn on Step motor with Backward</a><br>
    <a href="/on180">Turn off Step motor</a><br>
  </p>
  <div>Read Distance Sensor Value</div>
  <div>Distance: <span id="distance">0</span> cm</div>

  <script>
    function getDistance() {
      var xhr = new XMLHttpRequest();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("distance").innerHTML = this.responseText;
        }
      };
      xhr.open("GET", "/distancevalue");
      xhr.send();
    }
    setInterval(getDistance, 1000);
  </script>
</body>
</html>
)=====";

void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", MAIN_page);
}

void handleMotorMovement() {
  // Lấy đường dẫn được yêu cầu
  String path = server.uri();

  // Kiểm tra đường dẫn và điều khiển di chuyển tương ứng
  if (path == "/on30") {
    for (int i = 0; i < stepsPerRevolution; i++) {
      myStepper.step(1);
      delay(2); // Add a small delay between steps
    }
  } else if (path == "/on90") {
    for (int i = 0; i < stepsPerRevolution; i++) {
      myStepper.step(-1);
      delay(2); // Add a small delay between steps
    }
  } else if (path == "/on180") {
    myStepper.step(0);
  }

  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", MAIN_page);
}

void handleDistanceValue() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.println(distance);
  server.send(200, "text/plain", String(distance));
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myStepper.setSpeed(15);
  Serial.begin(9600);

  // Kết nối tới mạng WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());

  // Đăng ký các xử lý HTTP cho web server
  server.on("/", handleRoot);
  server.on("/on30", handleMotorMovement);
  server.on("/on90", handleMotorMovement);
  server.on("/on180", handleMotorMovement);
  server.on("/distancevalue", handleDistanceValue);

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
  server.handleClient();

  // You can add your non-blocking code here
}

