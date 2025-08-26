#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include "html.h"

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Tan 2";
const char* password = "111222333";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

const int trigPin = 14; //D5
const int echoPin = 12; //D6
unsigned long duration;
int distance;

void ketnoi() {
  String s =  MAIN_page;
  server.send(200, "text/html", s);
}

void setup() {
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  // Kết nối tới mạng WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
  Serial.println(WiFi.localIP());
  server.on("/", ketnoi);
  server.on("/docdulieu", docdulieu);

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void docdulieu() {
   digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds (10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.println(distance);
  server.send(200, "text/html", String(distance));
}

void loop() {
  server.handleClient();
  }