#include <Servo.h>     
Servo servo; 

int pos = 0;
int echo = 6;
int trig = 7;
int count = 0;

void setup() { 
  servo.attach(9);
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  Serial.begin(9600);
} 

void loop() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  float duration = pulseIn(echo, HIGH);
  float distance = duration * 0.034 / 2;
  Serial.println("Distance Measure = ");
  Serial.println(distance);
  Serial.println("cm");

  if(distance < 20) {
    for(int i = 0; i <180; i++) {
      servo.write(i);
      delay(10);
    }
    delay(500);
    for(int i = 180; i >0; i--) {
      servo.write(i);
      delay(10);
    }
    delay(500);
  }

  delay(200);
}