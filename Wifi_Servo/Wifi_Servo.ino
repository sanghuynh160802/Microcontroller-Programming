#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

// Thiết lập chân GPI2 tương ứng với chân D4 trên ESP8266 cho SERVO
const int SERVO_PIN = 2; //D4

// Thiết lập tên và mật khẩu của mạng WiFi
const char* ssid = "Galaxy M5144B2";
const char* password = "12345678";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);
// Khởi tạo đối tượng Servo
Servo servo;


 void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", 
  "<html><body><p><a href=\"/on30\">Turn on Servo with 30 degree<br></a></p><p><a href=\"/on90\">Turn on Servo with 90 degree<br></a><a href=\"/on180\">Turn on Servo with 180 degree<br></a></p></body></html>");
 }
void handleOn0() {
  server.send(200, "text/html",
  "<html><body><p><br><a href=\"/on30\">Turn on Servo with 30 degree</a><br><a href=\"/on90\">Turn on Servo with 90 degree<br></a><a href=\"/on180\">Turn on Servo with 180 degree<br></a></p></body></html>");
  servo.write(0);
}
void handleOn30() {
  server.send(200, "text/html",
  "<html><body><p><br><a href=\"/on30\">Turn on Servo with 30 degree</a><br><a href=\"/on90\">Turn on Servo with 90 degree<br></a><a href=\"/on180\">Turn on Servo with 180 degree<br></a></p></body></html>");
  servo.write(30);
  
}

void handleOn90() {
  server.send(200, "text/html", 
  "<html><body><p><br><a href=\"/on30\">Turn on Servo with 30 degree</a><br><a href=\"/on90\">Turn on Servo with 90 degree<br></a><a href=\"/on180\">Turn on Servo with 180 degree<br></body></html>");
  servo.write(90);
}

void handleOn180() {
  server.send(200, "text/html", 
  "<html><body><p><br><a href=\"/on30\">Turn on Servo with 30 degree</a><br><a href=\"/on90\">Turn on Servo with 90 degree<br></a><a href=\"/on180\">Turn on Servo with 180 degree<br></a></body></html>");
  servo.write(180);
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

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
   server.handleClient();


  delay(20);
}