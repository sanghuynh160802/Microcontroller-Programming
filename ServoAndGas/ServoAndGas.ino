#include<Servo.h>
Servo servo;
int servoPin = 9;
int gasPin = 0;
int gasValue = 0;
void setup() {
  servo.attach(servoPin);
  Serial.begin(9600);

}

void loop() {
  // read gas values
   gasValue = analogRead(gasPin);
   Serial.print("gas value: ");
   Serial.println(gasValue);
   
   // Alarm when gas value exceed limit
   if(gasValue>=90){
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
