#include <SoftwareSerial.h>
SoftwareSerial HC05_slave(2,3);
int in1 = 9;
int in2 = 10;
int en1 = 5;
String readStr;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  HC05_slave.begin(9600);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(en1, OUTPUT);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("efwef");
  if (HC05_slave.available()) {
      readStr = HC05_slave.readString();
      readStr.trim();
      Serial.println(HC05_slave.readString());

      if(readStr == "forward") {
        analogWrite(en1, 255);
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);  
      }
      else if(readStr == "backward") {
        analogWrite(en1, 255);
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
      }
      else {
        analogWrite(en1, 80);
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
      }
  }
  delay(300);
}
