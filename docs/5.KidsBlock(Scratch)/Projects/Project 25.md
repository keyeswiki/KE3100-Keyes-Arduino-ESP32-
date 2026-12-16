### 5.4.11 Auto-Irrigation System

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit to disturb normal operations but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 5.4.11.1 Introduction

In this project, we stimulate irrigation via a water pump controlled by a relay module. Besides, we also determine whether there is water in the pool through water level sensor, and detect the soil humidity by soil humidity sensor. In this way, the system will be more intelligent in controlling the water pump. You can also ask the values and the voice module will answer you.

![Img](../media/cout10.png)

In this experiment, we implement a smart irrigation system by a soil humidity sensor, a water level sensor, a relay module and a water pump. We connect the two sensors on ESP32 development board and program to read their output values to control the relay and water pump. 

If the soil is very dry, the relay will turn on to control the water pump to irrigate plants; And if the water level is too low, the water pump will not be able to work, and the buzzer will alarm. In this way, plant watering and water level controlling are automatized, which raises production efficiency and reduces the time and efforts of manual operations.

#### 5.4.11.2 Wiring Diagram

- Connect the soil humidity sensor to io32.
- Connect the water level sensor to io33.
- Connect the passive buzzer to io16.
- Connect the TXD pin of the voice module to io5, RXD to io23.
- Connect the LCD1602 to BUS I2C: SDAto (SDA:IO21); SCLto (SCL:IO22).
- Connect the S pin of the relay to io25, NO to the ESP32 board’s 3V3 pin.
- Connect the red line of the water pump to the relay COM, the black line to the ESP32 board’s GND pin.

![Img](../media/couj102.png)

#### 5.4.11.3 Code Flow

![Img](../media/flo10.png)

#### 5.4.11.4 Test Code

Open `5_4_11_Auto-Irrigation.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code32.png)

#### 5.4.11.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, insert the soil humidity sensor into a potted plant and put water into the plastic box. The LCD1602 will display the detected values in real time. 

Say hello to the house to activate the Xiaozhi, and you can ask it to tell you the values. It will broadcast these values.

When the value detected by the soil humidity sensor is lower than the set threshold, the buzzer emits alarm 1, indicating that the soil is too dry.

When the detected water level value is lower than the set threshold, the buzzer emits alarm 2, indicating that the water needs to be added in the box.

When the detected soil humidity value is lower than the set threshold, while the water level value is higher than its threshold, it pumps water for irrigation.

![Img](../media/Auto-Irrigation.gif)

**To sum up, we have achieved an analog auto-irrigation system in this project, which intelligently controls the on and off of the water pump according to the water level. In application, this system usually goes for household and agricultural production.**