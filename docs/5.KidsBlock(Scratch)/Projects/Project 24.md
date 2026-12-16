### 5.4.10 Water Level Monitoring System

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit to disturb normal operations but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 5.4.10.1 Introduction

In this project, we will demonstrate how to use a water level sensor, passive buzzer, relay, water pump, voice module and LCD1602 display to constitute an intelligent water level monitoring system. 

The system measures water level. When it reaches the set threshold, the buzzer alarms. You can also ask the values and the voice module will answer you.

![Img](../media/cout8-1.png)

The water level monitoring system supervises the change of water level to identify problems in time and take measures to avoid disasters. It is widely used in water conservancy projects, urban drainage and environmental monitoring.

#### 5.4.10.2 Wiring Diagram

- Connect the water level sensor to io33.
- Connect the passive buzzer to io16.
- Connect the TXD pin of the voice module to io5, RXD to io23.
- Connect the LCD1602 to BUS I2C: SDAto (SDA:IO21); SCLto (SCL:IO22).
- Connect the S pin of the relay to io25, NO to the ESP32 board’s 3V3 pin.
- Connect the red line of the water pump to the relay COM, the black line to the ESP32 board’s GND pin.

![Img](../media/couj92.png)

#### 5.4.10.3 Code Flow

![Img](../media/flo9.png)

#### 5.4.10.4 Test Code

Open `5_4_10_Water-Level-Testing-System.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code31.png)

#### 5.4.10.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and put water into the plastic box. The LCD1602 will display the detected water level values in real time. 

Say hello to the house to activate the Xiaozhi, and you can ask the water level value. It will broadcast this value.

When the detected value exceeds than the set threshold, the buzzer emits sound to alarm. At this moment, you can ask the Xiaozhi to water the plants.

![Img](../media/Water-Level-Testing-System.gif)