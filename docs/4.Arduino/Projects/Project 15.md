### 4.4.1 Lighting System

#### 4.4.1.1 Introduction

![Img](../media/cout1.png)

In this experiment, we will adopt Arduino ESP32 board to guide you to implement a lighting system and simulate real-life scenes to control light via voice.

#### 4.4.1.2 Wiring Diagram

- Connect the LED to io27.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj13.png)

#### 4.4.1.3 Code Flow

![Img](../media/flo1.png)

#### 4.4.1.4 Test Code

Open `4_4_1_Lighting-System.ino` in Arduino IDE.

```c++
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
```

#### 4.4.1.5 Test Reuslt

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and you can control the LED by the voice module.

Say “Hello Xiaozhi” in Chinese to activate the module. It will reply you “what can I help you” in Chinese. If you want to set it to English, you need to write instruction and voice command words by yourself.

The command parameters of the voice command words received by the module can be viewed on the serial monitor.

Say command words such as “turn on the light” / “I’m back”, and the serial port prints the command parameter “1” and it replies you lights on.

Say “brighten the light up”, and the serial port prints “3” and it replies lights turning up; Say “turn the light down”, and the serial port prints “4” and it replies lights turning down.

Say words such as “turn off the light” / “I’m out”, and the serial port prints “2” and it replies you lights out.

![Img](../media/Lighting-System.gif)