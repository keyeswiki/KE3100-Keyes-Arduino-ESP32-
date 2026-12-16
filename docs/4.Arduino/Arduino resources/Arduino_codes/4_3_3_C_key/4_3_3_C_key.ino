const int Buzzer_Pine = 16;

void setup() {
  pinMode(Buzzer_Pine, OUTPUT);
}

void loop() {
  tone(Buzzer_Pine, 262); 
  delay(500);
  tone(Buzzer_Pine, 294); 
  delay(500);
  tone(Buzzer_Pine, 330); 
  delay(500);
  tone(Buzzer_Pine, 349); 
  delay(500);
  tone(Buzzer_Pine, 392); 
  delay(500);
  tone(Buzzer_Pine, 440); 
  delay(500);
  tone(Buzzer_Pine, 494); 
  delay(500);
  noTone(Buzzer_Pine); 
  delay(1000);
}