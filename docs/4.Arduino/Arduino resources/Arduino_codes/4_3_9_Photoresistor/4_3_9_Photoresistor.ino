const int Photoresistor_Pin = 34;

void setup() {
  Serial.begin(9600);
  pinMode(Photoresistor_Pin,INPUT);
}

void loop() {
  int ReadValue = analogRead(Photoresistor_Pin);
  Serial.print("Photoresistor value: ");
  Serial.println(ReadValue);
  delay(500);
}