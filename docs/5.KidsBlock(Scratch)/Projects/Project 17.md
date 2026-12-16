### 5.4.3 Anti-theft Alarm System

#### 5.4.3.1 Introduction

![Img](../media/cout3.png)

In this project, we use an LED, a voice module and a buzzer to consist an alarm system. When you find someone, you can say words like “someone’s here” to make the buzzer to alarm and the LED to light up.

#### 5.4.3.2 Wiring Diagram

- Connect the LED to io27.

- Connect the passive buzzer to io16.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj33.png)

#### 5.4.3.3 Code Flow

![Img](../media/flo3.png)

#### 5.4.3.4 Test Code

Open `5_4_3_Burglar-Alarm-System.sb3`.

![Img](../media/KidsBlock-code25.png)

#### 5.4.3.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you can control the buzzer and LED by voice.

Say hello to the house to activate the Xiaozhi, and you can say words like “someone’s here”, “someody’s coming”, and it replies yes and enables the buzzer to alarm and the LED to light up. When you say words like “no one is here”, it will also answer you with the buzzer not alarming and LED off.

![Img](../media/Burglar-Alarm-System.gif)