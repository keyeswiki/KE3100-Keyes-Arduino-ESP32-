#include <SoftwareSerial.h>

const int RX_PIN = 23; 
const int TX_PIN = 5; 

SoftwareSerial mySerial(RX_PIN, TX_PIN); 

void setup() {
  Serial.begin(9600); 
  mySerial.begin(9600); 
  Serial.println("System initialized");
}

void loop() {
  if (mySerial.available()) { 
    int command = mySerial.read();     
    mySerial.println(command); 
    Serial.println(command); 
  }
}