#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include "html.h"
#include "DHT.h"

#define DHTPIN 4     // Digital pin connected to the DHT sensor
#define DHTTYPE DHT11   // DHT 11

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Gia Vy";
const char* password = "legiavy1209";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

DHT dht(DHTPIN, DHTTYPE);

void ketnoi() {
  String s =  MAIN_page;
  server.send(200, "text/html", s);
}

void setup() {
  Serial.begin(9600);
  // Kết nối tới mạng WiFi
  WiFi.begin(ssid, password);
  dht.begin();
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
  float h = dht.readHumidity();
  float tC = dht.readTemperature(); // Temperature in Celsius
  float tF = dht.readTemperature(true); // Temperature in Fahrenheit

  String response = String(h) + ";" + String(tC) + ";" + String(tF);
  server.send(200, "text/html", response);
}

void loop() {
  server.handleClient();
}