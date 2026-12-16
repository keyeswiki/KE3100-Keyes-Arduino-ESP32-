const int SteamPin = 35;  

void setup() {
  Serial.begin(9600); 
  pinMode(SteamPin,INPUT);
}

void loop() {
  int ReadValue = analogRead(SteamPin);
  Serial.print("Steam Value: ");
  Serial.println(ReadValue);
  delay(500);
}