int InfraredPin = 2;
int LED = 13;
void setup() {
  // put your setup code here, to run once:
  pinMode(LED, OUTPUT);
  pinMode(InfraredPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(InfraredPin) == HIGH){
    digitalWrite(LED, HIGH);
    Serial.println("anything moved in!");
  }
  else{
    digitalWrite(LED, LOW);
    Serial.println("nothing happens");
  }
  delay(1000);
}
