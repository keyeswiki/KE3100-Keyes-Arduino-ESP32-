### 5.4.2 Light Control System

#### 5.4.2.1 Introduction

In this project, we will construct a light control system by a photoresistor and an LED. It is an intelligent system to adjust light, which saves energy and enhance efficiency as well. 

![Img](../media/cout2.png)

This system is compatible with multiple conditions. Thanks to its photoresistor, it is able to detect the light intensity in day or at night, realizing a more intelligent and energy-saving system. 

When the photoresistor detects that ambient brightness is lower than the set value, LED lights up. On the contrary, if the ambient light intensity is higher than the set value, photorisistor will send a different signal to turn off the LED. You can also ask what the current light intensity is, and the voice module will voice announce its analog value.

#### 5.4.2.2 Wiring Diagram

- Connect the LED to io27.

- Connect the photoresistor to io34.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj22.png)

#### 5.4.2.3 Code Flow

![Img](../media/flo2.png)

#### 5.4.2.4 Test Code

Open `5_4_2_Light-Control-System.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code24.png)

#### 5.4.2.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and when the value of the photoresistor is greater than 800 (in daytime), LED goes off. However, if the value is less than 800, LED will automatically light on. 

Say hello to the house to activate the Xiaozhi, and you can ask what the current light intensity is, and the voice module will voice announce its analog value: “The light intensity is being read” + “The current light intensity is” + “*the detected analog value of the photoresistor*”.

![Img](../media/Light-Control-System.gif)

**Various conditions adopt this type of system. Thanks to its photoresistor, it is able to detect the light intensity in day or at night, which saves energy and intellectualize the whole system. **