#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include "html.h"

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Hong Nhi";
const char* password = "02quankhai5";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

int LINE_SENSOR_PIN = D5;
int val = 0;
int distance;

void ketnoi() {
  String s =  MAIN_page;
  server.send(200, "text/html", s);
}

void setup() {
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
  val = digitalRead(LINE_SENSOR_PIN);
  Serial.println(val);
  server.send(200, "text/html", String(val));
}

void loop() {
  server.handleClient();
}
