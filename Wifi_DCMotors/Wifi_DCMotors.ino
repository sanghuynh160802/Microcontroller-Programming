#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>

// Thiết lập chân GPI2 tương ứng với chân D4 trên ESP8266 cho SERVO
const int input2 = 2;
const int input1 = 3;
const int enablePin = 5;

String key;
int state = 0;
int count = 0;
int value = 0;

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Win";
const char* password = "16082002";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);


void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", 
  "<html><body><p><br><a href=\"/on30\">Turn on DC with Forward</a><br><a href=\"/on90\">Turn on DC with Backward<br></a><a href=\"/on180\">Turn off DC<br></a></p></body></html>");
}
void handleOn0() {
  server.send(200, "text/html",
  "<html><body><p><br><a href=\"/on30\">Turn on DC with Forward</a><br><a href=\"/on90\">Turn on DC with Backward<br></a><a href=\"/on180\">Turn off DC<br></a></p></body></html>");
  analogWrite(enablePin, 255);
  digitalWrite(input1, HIGH);
  digitalWrite(input2, LOW);
}
void handleForward() {
  server.send(200, "text/html",
  "<html><body><p><br><a href=\"/on30\">Turn on DC with Forward</a><br><a href=\"/on90\">Turn on DC with Backward<br></a><a href=\"/on180\">Turn off DC<br></a></p></body></html>");
  analogWrite(enablePin, 255);
  digitalWrite(input1, HIGH);
  digitalWrite(input2, LOW);
}

void handleBackward() {
  server.send(200, "text/html", 
  "<html><body><p><br><a href=\"/on30\">Turn on DC with Forward</a><br><a href=\"/on90\">Turn on DC with Backward<br></a><a href=\"/on180\">Turn off DC<br></a></p></body></html>");
  analogWrite(enablePin, 255);
  digitalWrite(input1, LOW);
  digitalWrite(input2, HIGH);
}

void handleStop() {
  server.send(200, "text/html", 
  "<html><body><p><br><a href=\"/on30\">Turn on DC with Forward</a><br><a href=\"/on90\">Turn on DC with Backward<br></a><a href=\"/on180\">Turn off DC<br></a></p></body></html>");
  digitalWrite(input1, LOW);
  digitalWrite(input2, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(input2, OUTPUT);
  pinMode(input1, OUTPUT);
  pinMode(enablePin, OUTPUT);

  digitalWrite(input1, LOW);
  digitalWrite(input2, LOW);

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
  server.on("/on30", handleForward);
  server.on("/on90", handleBackward);
  server.on("/on180", handleStop);

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
  server.handleClient();
}
