const int input2 = 2;
const int input1 = 3;
const int enablePin = 5;
int pinGas = A0;

String key;
int state = 0;
int count = 0;
int value = 0;
void setup(){
  Serial.begin(9600);
  pinMode(input2, OUTPUT);
  pinMode(input1, OUTPUT);
  pinMode(enablePin, OUTPUT);
  
  digitalWrite(input1, LOW);
  digitalWrite(input2, LOW);

}

void loop(){
  key = Serial.readString();
  value = map(analogRead(pinGas), 0, 1023, 0, 255);

  Serial.print("Value :");
  Serial.println(value);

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
    forward(value);
    break;
  case 1:
    backward(value);
    break;
  case 2:
    forward(255);
    break;
  default:
    forward(255);
  }

  if (value < 28) {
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
