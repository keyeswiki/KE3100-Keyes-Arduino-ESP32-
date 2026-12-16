### 5.4.6 Voice Control Fan

#### 5.4.6.1 Introduction

Summer has arrived, and fans have become the saviors at home or on the farm. But do you find it a bit troublesome to manually control the fan every time? Just imagine, all you need to do is say some words and the fan will obediently follow your instructions. How convenient that would be!

In this project, we build a voice control fan system with a voice module and a motor, so you can turn on/off and adjust its speed by some words.

![Img](../media/cout5.jpg)

#### 5.4.6.2 Wiring Diagram

- Connect the motor IN- to io18 and IN+ to io19.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj64.png)

#### 5.4.6.3 Code Flow

![Img](../media/flo5.png)

#### 5.4.6.4 Test Code

Open `5_4_6_Voice-Control-Fan-System.sb3`.

![Img](../media/KidsBlock-code27.png)

#### 5.4.6.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and say hello to the house to activate the Xiaozhi.

Say words like “turn on the fan”, and it replies you and the fan starts to work. Say “speed up”, and the fan will rotate faster; Say “slow down”, the fan will rotate slower. When you say words like “turn off the fan”, it will also answer you with the fan stopping.

![Img](../media/Voice-Control-Fan-System.gif)