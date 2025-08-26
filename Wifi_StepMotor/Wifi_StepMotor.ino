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
const char* ssid = "Gia Vy";
const char* password = "legiavy1209";

// Khởi tạo đối tượng web server
ESP8266WebServer server(80);

void handleRoot() {
  // Gửi phản hồi HTTP về trang chủ
  server.send(200, "text/html", "<html><body><p><br><a href=\"/on30\">Turn on Step motor with Forward</a><br><a href=\"/on90\">Turn on Step motor with Backward<br></a><a href=\"/on180\">Turn off Step motor<br></a></p></body></html>");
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
  server.send(200, "text/html", "<html><body><p><br><a href=\"/on30\">Turn on Step motor with Forward</a><br><a href=\"/on90\">Turn on Step motor with Backward<br></a><a href=\"/on180\">Turn off Step motor<br></a></p></body></html>");
}

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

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

  // Bắt đầu lắng nghe các kết nối HTTP
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Xử lý các yêu cầu HTTP mới
  server.handleClient();

  // You can add your non-blocking code here
}

