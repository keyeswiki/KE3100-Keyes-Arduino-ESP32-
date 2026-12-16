### 5.4.1 Lighting System

#### 5.4.1.1 Introduction

![Img](../media/cout1.png)

In this experiment, we will adopt Arduino ESP32 board to guide you to implement a lighting system and simulate real-life scenes to control light via voice.

#### 5.4.1.2 Wiring Diagram

- Connect the LED to io27.
	- Connect the TXD pin of the voice module to io5, RXD to io23.


![Img](../media/couj13.png)

#### 5.4.1.3 Code Flow

![Img](../media/flo1.png)

#### 5.4.1.4 Test Code

Open `5_4_1_Lighting-System.sb3`.

![Img](../media/KidsBlock-code23.png)

#### 5.4.1.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you can control the LED by the voice module.

Say “Hello Xiaozhi” in Chinese to activate the module. It will reply you “what can I help you” in Chinese. If you want to set it to English, you need to write instruction and voice command words by yourself.

Say command words such as “turn on the light” / “I’m back”, it replies you lights on and the LED turns on.

Say “brighten the light up”, and the LED will get brighter; Say “turn the light down”, and the LED will get dimmer.

Say words such as “turn off the light” / “I’m out/sleep”, it replies you lights out and the LED turns off.

![Img](../media/Lighting-System.gif)