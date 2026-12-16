#include <SoftwareSerial.h>

const int RX_PIN = 23;
const int TX_PIN = 5;
const int LED_PIN = 27;

SoftwareSerial mySerial(RX_PIN, TX_PIN);

const int LED_OFF = 0;
const int LED_DIM = 50;
const int LED_MEDIUM = 150;
const int LED_BRIGHT = 255;

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600); 
  pinMode(LED_PIN, OUTPUT);
}

void loop() { 
  if (mySerial.available()) { 
    int command = mySerial.read(); 
    switch(command) {
      case 1: analogWrite(LED_PIN, LED_MEDIUM); break; 
      case 2: analogWrite(LED_PIN, LED_OFF); break;
      case 3: analogWrite(LED_PIN, LED_BRIGHT); break; 
      case 4: analogWrite(LED_PIN, LED_DIM); break; 
      default: break;
    }
    mySerial.println(command);
    Serial.println(command);
  }
}