int beeppin = 16;

int doremi[] = { 262, 294, 330, 370, 392, 440, 494,  
                 523, 587, 659, 698, 784, 880, 988,  
                 1047, 1175, 1319, 1397, 1568, 1760, 1967 }; 
int happybirthday[] = { 5, 5, 6, 5, 8, 7, 5, 5, 6, 5, 9, 8, 5, 5, 12, 10, 8, 7, 6, 11, 11, 10, 8, 9, 8 }; 
int meter[] = { 1, 1, 2, 2, 2, 4, 1, 1, 2, 2, 2, 4, 1, 1, 2, 2, 2, 2, 2, 1, 1, 2, 2, 2, 4 };

void setup() {
  pinMode(beeppin, OUTPUT); 
}

void loop() {
  for (int i = 0; i <= 24; i++) {                
    tone(beeppin, doremi[happybirthday[i] - 1]); 
    delay(meter[i] * 200); 
    noTone(beeppin); 
  }
}