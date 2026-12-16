### 4.4.3 Anti-theft Alarm System

#### 4.4.3.1 Introduction

![Img](../media/cout3.png)

In this project, we use an LED, a voice module and a buzzer to consist an alarm system. When you find someone, you can say words like “someone’s here” to make the buzzer to alarm and the LED to light up.

#### 4.4.3.2 Wiring Diagram

- Connect the LED to io27.

- Connect the passive buzzer to io16.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj33.png)

#### 4.4.3.3 Code Flow

![Img](../media/flo3.png)

#### 4.4.3.4 Test Code

Open `4_4_3_Burglar-Alarm-System.ino` in Arduino IDE.

```c++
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
```

#### 4.4.3.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and you can control the buzzer and LED by voice.

Say hello to the house to activate the Xiaozhi, and you can say words like “someone’s here”, “someody’s coming”, and it replies yes and enables the buzzer to alarm and the LED to light up. When you say words like “no one is here”, it will also answer you with the buzzer not alarming and LED off.

![Img](../media/Burglar-Alarm-System.gif)