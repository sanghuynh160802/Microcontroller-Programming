#include <SoftwareSerial.h>

#define LINE 5
int val = 0;

SoftwareSerial HC05_master(2,3); //tx,rx
void setup() {
  Serial.begin(9600);
  HC05_master.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  val = digitalRead(LINE);
  Serial.println(val);
  if(val==0){
    HC05_master.println("forward");
  }
  else{
    HC05_master.println("stop");
  }
  delay(500);  
}