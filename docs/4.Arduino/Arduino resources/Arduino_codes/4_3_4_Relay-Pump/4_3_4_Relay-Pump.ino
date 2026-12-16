const int RelayPin = 25; 

char content;

void setup() {
  Serial.begin(9600);
  pinMode(RelayPin,OUTPUT); 
}

void loop() {
  if(Serial.available() > 0) {
    if (Serial.read() == 'a') 
    {
      digitalWrite(RelayPin,HIGH);
      delay(400);
      digitalWrite(RelayPin,LOW);
      delay(700);
    }
  }
}