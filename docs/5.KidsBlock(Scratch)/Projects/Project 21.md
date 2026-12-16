### 5.4.7 Smart Feeding System

#### 5.4.7.1 Introduction

In this project, the ultrasonic module detects whether animals are in the feeding area, and the Servo automatically opens the feed box for fowls. Besides, IOT enables remote monitoring of such feeding systems which provides much convenience. 

![Img](../media/cout6.png)

We also add a voice module to broadcast the distance value between the livestock and the feed box. Overall, the automation and remote operation are optimizing the feeding for this system.

#### 5.4.7.2 Wiring Diagram

- Connect the servo to io26.

- Connect the Echo of ultrasonic module to io13 and Trig to io14.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj63.png)

#### 5.4.7.3 Code Flow

![Img](../media/flo6.png)

#### 5.4.7.4 Test Code

Open `5_4_7_Intelligent-Feeding-System.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code28.png)

#### 5.4.7.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and the feed box will open when the detected distance within 2cm to 7cm.

Say hello to the house to activate the Xiaozhi, and you can ask what is the distance now, and the voice module will reveal the value: “The distance is being read” + “The current distance is” + “*the detected distance value*” + “cm”.

![Img](../media/Intelligent-Feeding-System.gif)

⚠️ **ATTENTION**

Do not put your fingers into the box to avoid nipping! Do not block the door with something to avoid damaging servo!