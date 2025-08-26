#include<Servo.h>
Servo servo;
int servoPin = 9;
int gasPin = 0;
int LIGHT = 0;
int val = 0;
void setup() {
  servo.attach(servoPin);
  Serial.begin(9600);

}

void loop() {
  // read gas values
   val = analogRead(LIGHT);
   Serial.print("Light value: ");
   Serial.println(val);
   
   // Alarm when gas value exceed limit
   if(val<800){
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
   delay(100);



}
