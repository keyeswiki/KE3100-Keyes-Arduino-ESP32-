### 5.4.8 Temperature Control System

#### 5.4.8.1 Introduction

In this project, we will demonstrate how to use temperature and humidity sensor, fan, voice module and LCD1602 display to constitute an intelligent temperature and humidity control system.

The system measures ambient temperature and humidity and controls fan to cool down as needed. When the temperature exceeds the set threshold, the fan automatically turns on to reduce the ambient temperature below the set value. Meanwhile, the current temperature and humidity values will be displayed on LCD1602. You can also ask these values and the voice module will answer you.

Therefore, it realizes automatic adjustment of ambient temperature and humidity, which helps farm owners monitor and control the environment of the farm, and improves agricultural production efficiency.

![Img](../media/cout7.png)

#### 5.4.8.2 Wiring Diagram

- Connect the XHT11temperature and humidity sensor to io17.

- Connect the motor IN- to io18 and IN+ to io19.

- Connect the TXD pin of the voice module to io5, RXD to io23.

- Connect the LCD1602 to BUS I2C: SDA to (SDA:IO21); SCL to (SCL:IO22).

![Img](../media/couj74.png)

#### 5.4.8.3 Code Flow

![Img](../media/flo7.png)

#### 5.4.8.4 Test Code

Open `5_4_8_Tem-Hum-Control-System.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/KidsBlock-code29.png)

#### 5.4.8.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and the LCD1602 will display the detected temperature and humidity values of the XHT11 sensor. When the temperature reaches 28°C or the humidity exceeds 70%RH, the fan will turn on to dissipate heat. When they are lower than the two values, the fan will turn off (the fan just simulates heat dissipation, so the effect is not good), which saves energy for the farm.

Say hello to the house to activate the Xiaozhi, and you can ask the current temperature and humidity value. It will broadcast the temperature value in Celsius and the humidity in percentage.

![Img](../media/Tem-Hum-Control-System.gif)