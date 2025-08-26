#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Servo.h>
#include "html.h"

// Thiết lập chân GPI2 tương ứng với chân D4 trên ESP8266 cho SERVO
const int SERVO_PIN = 2; //D4

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Tan 2";
const char* password = "111222333";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);
// Khởi tạo đối tượng Servo
Servo servo;
String s = MAIN_page;


void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", s);
 }


void handleOn30() {
  servo.write(30);
  delay(1000);
  servo.write(0);
  delay(1000);
  
}

void handleOn90() {
  servo.write(90);
  delay(1000);
  servo.write(0);
  delay(1000);
}

void handleOn180() {
  servo.write(180);
  delay(1000);
  servo.write(0);
  delay(1000);
}

void handleOff() {
  servo.write(0);
}

void setup() {
  servo.attach(SERVO_PIN);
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
  server.on("/on30", handleOn30);
  server.on("/on90", handleOn90);
  server.on("/on180", handleOn180);
  server.on("/off", handleOff);

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
  server.handleClient();
}
