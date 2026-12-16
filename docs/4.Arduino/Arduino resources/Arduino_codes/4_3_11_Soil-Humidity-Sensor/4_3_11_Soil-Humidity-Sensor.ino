const int SoilHumidityPin = 32;

void setup() {
  Serial.begin(9600);
  pinMode(SoilHumidityPin,INPUT); 
}

void loop() {
  int ReadValue = analogRead(SoilHumidityPin);
  Serial.print("SoilHumidity Value: ");
  Serial.println(ReadValue);
  delay(500);
}