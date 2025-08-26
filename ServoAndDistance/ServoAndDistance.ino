#include <Servo.h>     
Servo myservo; 

int pos = 0;
int echo = 6;
int trig = 7;
float values[5];
int count = 0;
void sort(float *values) {
  for(int i=0; i < 5; i++) {
    for(int j = i; j < 5;j++){
      if(values[i] < values[j]) {
        float temp = values[i];
        values[i]=values[j];
        values[j]=temp;
      }
    }
  }
}
void setup() { 
  myservo.attach(9);
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  Serial.begin(9600);
  for(int i = 0; i < 5; i++) {
    values[i]=0;
  }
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

  float mapval = map(distance, 0,40, 0,180);
  if(count == 5) {
    count = 0;
  }
  values[count++] = mapval;
  sort(values);
  Serial.print("value = ");
  for(int i = 0; i < 5; i++) {
    Serial.print(values[i]);
    Serial.print(" ");
  }
  Serial.println();
  myservo.write(values[2]);

  delay(15);
}
