#include<Stepper.h>
#define IN1 8
#define IN2 10
#define IN3 9
#define IN4 11

int stepsPerRevolution = 2048;
Stepper myStepper(stepsPerRevolution, IN1, IN2, IN3, IN4);

void setup() {
  // put your setup code here, to run once:
  myStepper.setSpeed(15);
}

void loop() {
  // put your main code here, to run repeatedly:
  myStepper.step(-stepsPerRevolution);
  delay(1000);

  myStepper.step(stepsPerRevolution);
  delay(1000);
}