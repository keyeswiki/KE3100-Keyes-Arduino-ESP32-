### 5.5.5 WIFI Control Smart Farm

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause a short circuit or modules to be out of work. If batteries get wet, even explosion may occur. Do be extra careful! For younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

![Img](../media/cout11.png)

#### 5.5.5.1 Introduction

Here we will provide you with a detailed introduction on how to use the ESP32 board to implement a WiFi web control smart farm management system, including soil moisture sensor, water level sensor, XHT11 temperature and humidity sensor, steam sensors, relays, water pump modules, photoresistor, LED module, fan, and servo motor. This project includes ESP32 WiFi configuration, web  page setup, and remote monitoring and control by programming. Whether you are an IoT  beginner or an experienced developer, this project will help you master the development of ESP32 WiFi web remote monitoring and control system.

#### 5.5.5.2 Wiring Diagram

⚠️ **You do not need to disassemble the smart farm and re-connect the module. Here this disgram will be convenient for you to program and write code.**

|  #   |                  Module                   |       ESP32 board S pin       | ESP32 board V pin | ESP32 board G pin |
| :--: | :---------------------------------------: | :---------------------------: | :---------------: | :---------------: |
|  1   |                    fan                    |    io18(IN-) \| io19(IN+)     |         V         |         G         |
|  2   |              LCD1602 module               | I2C（SDA(io21) \| SCL(io22)） |         V         |         G         |
|  3   | XHT11temperature<br />and humidity sensor |             io17              |         V         |         G         |
|  4   |               steam sensor                |             io35              |         V         |         G         |
|  5   |               photoresistor               |             io34              |         V         |         G         |
|  6   |                   servo                   |             io26              |         V         |         G         |
|  7   |              passive buzzer               |             io16              |         V         |         G         |
|  8   |                    LED                    |             io27              |         V         |         G         |
|  9   |            water level sensor             |             io33              |         V         |         G         |
|  10  |           soil humidity sensor            |             io32              |         V         |         G         |
|  10  |           relay and water pump            |             io25              |         V         |         G         |

#### 5.5.5.3 Code Flow

![Img](../media/flo12.png)

#### 5.5.5.4 Test Code

Open `5_5_5_WiFi-HTML-Smart-Farm.sb3`.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

![Img](../media/couj-00.png)

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

**Complete Code**

![Img](../media/KidsBlock-code21.png)

#### 5.5.5.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.  

![Img](../media/abcouj0114.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address). You can touch the screen with two fingers and slide it to zoom in. 

![Img](../media/webpag.png)

The web page displays the current temperature, humidity, water level, soil humidity, LED, fan, feed box, water pump and music and so on. Moreover, we can operate these devices through mobile phones or tablets.

![Img](../media/WiFi-HTML-Smart-Farm.gif)

|    Sensor Values    | Controllable Devices |
| :-----------------: | :------------------: |
|   Temperature (℃)   |         LED          |
|   Humidity (%rh)    |         Fan          |
|   Water level (%)   |       Feed box       |
|    Rainfall (%)     |      Water pump      |
| Brightness (0~4095) |        Music         |
|  Soil humidity (%)  |                      |

We can operate these devices remotely via mobile phones or computers.

![Img](../media/cou118.png)

In this project, we stimulate a smart farm with intelligent and remote management. Such technology facilitates the control of equipment and improves agricultural efficiency and quality, which make Internet of Things, informatization, automation and intelligence possible.