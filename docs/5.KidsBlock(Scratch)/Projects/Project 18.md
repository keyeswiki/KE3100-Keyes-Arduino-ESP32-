### 5.4.4 Rain Detection System

***Sprinkling water on sensors(except steam sensor) may cause a short circuit or modules to be out of work. If batteries get wet, even explosion may occur. Do be extra careful! For younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 5.4.4.1 Introduction

In this project, we will create a rain detection system by a steam sensor, a buzzer, a voice module and an LCD1602 module. When rain is detected, ESP32 triggers various actions like sending message, activating sprinklers and turning on lights. Through this system, rainfall amount can be monitored, and water leakage can also be detected on roofs or in buildings. 

![Img](../media/cout4.png)

If there is rainy, the LCD shows the rain volume in percentage, and if you ask the rain volume, the voice module will roadcast the current percentage value. It is particularly useful for outdoor gardening or agriculture, enabling users to take necessary precautions to avoid overwatering plants.

#### 5.4.4.2 Wiring Diagram

- Connect the steam sensor to io35.

- Connect the passive buzzer to io16

- Connect the TXD pin of the voice module to io5, RXD to io23.

- Connect the I2C LCD1602 to BUS I2C: SDA to (SDA:IO21); SCL to (SCL:IO22).

![Img](../media/couj42.png)

#### 5.4.4.3 Code Flow

![Img](../media/flo4.png)

#### 5.4.4.4 Test Code

Open `5_4_4_Rainwater-Detection-System.sb3`.

**The threshed in the code can be modified accoeding to actual conditions.**

![Img](../media/KidsBlock-code26.png)

#### 5.4.4.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and the LCD1602 module shows the percentage of the detected current rainfall volume. The larger the percentage is, the louder the alarm sound of the buzzer will be.

Say hello to the house to activate the Xiaozhi, and you can ask what is the current rain volume, and the voice module will roadcast the current percentage value.

![Img](../media/Rainwater-Detection-System.gif)