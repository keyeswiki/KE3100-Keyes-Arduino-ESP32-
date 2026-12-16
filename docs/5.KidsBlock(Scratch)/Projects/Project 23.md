### 5.4.9 Soil Humidity Monitoring System

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit or modules to be out of work but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 5.4.9.1 Introduction

In this project, we will demonstrate how to use soil humidity sensor, passive buzzer, relay, water pump, voice module and LCD1602 display to constitute an intelligent soil humidity monitoring system. 

The system measures soil humidity. When it does not reach the set threshold, humidity percentage values will be displayed on LCD1602 and the buzzer alarms. You can also ask the values and the voice module will answer you.

![Img](../media/cout8.png)

We adopt LCD1602 to reveal the real-time value of soil humidity value. When the value is lower than the set minimum humidity, the buzzer will emit sound to prompt farmers of irrigation.

#### 5.4.9.2 Wiring Diagram

- Connect the soil humidity sensor to io32.
- Connect the buzzer to io16.
- Connect the TXD pin of the voice module to io5, RXD to io23.
- Connect the LCD1602 to BUS I2C: SDA to (SDA:IO21), SCL to (SCL:IO22).
- Connect the S pin of the relay to io25, NO to the ESP32 board’s 3V3 pin.
- Connect the red line of the water pump to the relay COM, the black line to the ESP32 board’s GND pin.

![Img](../media/couj82.png)

#### 5.4.9.3 Code Flow

![Img](../media/flo8.png)

#### 5.4.9.4 Test Code

Open `5_4_9_Soil-Humidity-Testing-System.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code30.png)

#### 5.4.9.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and insert the sensor into soil. The LCD1602 will display the detected humidity values in real time. 

Say hello to the house to activate the Xiaozhi, and you can ask the humidity value. It will broadcast the humidity in percentage.

When the value detected by the soil humidity sensor is lower than the set threshold, the buzzer emits sound to alarm. At this moment, you can ask the Xiaozhi to water the plants.

![Img](../media/Soil-Humidity-Testing-System.gif)