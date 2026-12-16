#include <ESP32Servo.h> 
Servo myservo; 

int pos = 0; 
int servoPin = 26;
                
void setup() {
  myservo.attach(servoPin);  
  myservo.write(180);
  delay(1000);
}

void loop() {
  for (pos = 180; pos >= 80; pos -= 1) {
    myservo.write(pos);   
    delay(15);  
  }
  for (pos = 80; pos <= 180; pos += 1) {
    myservo.write(pos); 
    delay(15);  
  }
}