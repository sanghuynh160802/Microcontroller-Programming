#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>

// Thiết lập chân GPI2 tương ứng với chân D4 trên ESP8266 cho LED
const int LED_PIN = 2; //4

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Tan 2";
const char* password = "111222333";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", 
  "<html><body><p><a href=\"/on\">Turn on the LED</a></p><p><a href=\"/off\">Turn off the LED</a></p></body></html>");
}

void handleOn() {
  // Bật LED
  digitalWrite(LED_PIN, HIGH);
  // Gửi phản hồi HTTP về trang bật LED
  server.send(200, "text/html",
  "<html><body><p>LED was ON.<br><a href=\"/on\">Turn on the LED</a></p><p><a href=\"/off\">Turn off the LED</a></p></body></html>");
}

void handleOff() {
  // Tắt LED
  digitalWrite(LED_PIN, LOW);
  // Gửi phản hồi HTTP về trang tắt LED
  server.send(200, "text/html", 
  "<html><body><p>LED was OFF.<br><a href=\"/on\">Turn on the LED</a></p><p><a href=\"/off\">Turn off the LED</a></p></body></html>");
}

void setup() {
  // Khởi tạo chân GPIO cho LED và đặt nó là OUTPUT
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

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
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
  server.handleClient();
}