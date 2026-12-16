#include <SoftwareSerial.h>

const int RX_PIN = 23;
const int TX_PIN = 5;
const int buzzerPin = 16;  
const int ledPin = 27; 

SoftwareSerial mySerial(RX_PIN, TX_PIN);

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);
  pinMode(buzzerPin,OUTPUT);
  pinMode(ledPin,OUTPUT);
}

void loop() {
  if (mySerial.available()) {
    int command = mySerial.read(); 
    if(command == 21){
      digitalWrite(ledPin,HIGH);

      for(int i = 200; i<=1000; i+=10){ 
        tone(buzzerPin,i);
        delay(10);
      }
    }
    else if(command == 22){
      noTone(buzzerPin);
      digitalWrite(ledPin,LOW);
    }
    mySerial.println(command);
    Serial.println(command);
  }  
}