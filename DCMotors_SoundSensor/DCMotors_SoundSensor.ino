const int input2 = 2;
const int input1 = 3;
const int enablePin = 5;

const int trigPin = 10;
const int echoPin = 9;
unsigned long duration;
int distance;

String key;
int state = 0;
int count = 0;
int value = 0;
void setup(){
  Serial.begin(9600);
  pinMode(input2, OUTPUT);
  pinMode(input1, OUTPUT);
  pinMode(enablePin, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  digitalWrite(input1, LOW);
  digitalWrite(input2, LOW);

}

void loop(){
  key = Serial.readString();
  // put your main code here, to run repeatedly:
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;
  Serial.println("Distance Measure = ");
  Serial.println(distance);
  Serial.println("cm");

  Serial.println(state);
  if (key == "forward\n") {
    Serial.println("Forward Start :");
    state = 0;
  }
  if (key == "backward\n") {
    Serial.println("Backward Start :");
    state = 1;
  }
  if (key == "default\n") {
    Serial.println("Default Start :");
    state = 2;
  }
  if (key == "stop\n") {
    Serial.println("Stop!!!");
    state = -1;
  }

  switch (state) {
  case -1:
    stop();
    break;
  case 0:
    forward(255);
    break;
  case 1:
    backward(255);
    break;
  case 2:
    forward(255);
    break;
  default:
    forward(255);
  }

  if (distance < 10) {
    stop();
  }
  delay(2000);
}

void stop() {
  digitalWrite(input1, LOW);
  digitalWrite(input2, LOW);
}

void defaultS(int dutycycle) {
  // Động cơ A
  analogWrite(enablePin, dutycycle);
  digitalWrite(input1, HIGH);
  digitalWrite(input2, LOW);
}

void backward(int dutycycle) {
  // Động cơ A
  analogWrite(enablePin, dutycycle);
  digitalWrite(input1, LOW);
  digitalWrite(input2, HIGH);
}

void forward(int dutycycle) {
  // Động cơ A
  analogWrite(enablePin, dutycycle);
  digitalWrite(input1, HIGH);
  digitalWrite(input2, LOW);
}
