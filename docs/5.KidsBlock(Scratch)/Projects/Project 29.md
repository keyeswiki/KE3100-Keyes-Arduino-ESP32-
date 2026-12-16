### 5.5.3 WiFi Control Buzzer and Fan

#### 5.5.3.1 Introduction

Here we introduce you how to control buzzer and fan by ESP32 board and WIFI. This project covers ESP32 WIFI configuration, circuit design and how to remote control through programming. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to control these modules by commands from web pages. Through the experiment, whether you are a beginner or an electronics enthusiast, you can master WIFI control ESP32, making your project more flexible and powerful in remote control.

#### 5.5.3.2 Working Principle

Let’s assume the ESP32 IP address is 192.168.XX.XX. Here is how it works:

When you enter 192.168.XX.XX in the web browser’s search box, search and  navigate to the webpage. The browser sends a request to the ESP32, and  the ESP32 responds with a webpage that contains on/off buttons for  controlling the buzzer and on/off buttons for the fan.

When you click “X” on the webpage, the buzzer sounds and responds to the control webpage; when you click “√”, the buzzer does not sound and  responds to the control webpage.

Similarly, when you click “X” on the webpage, the fan rotates and responds to the control webpage; when you click “√”, the fan does not rotate and responds to the control webpage.

#### 5.5.3.3 Wiring Diagram

- Connect the passive buzzer to io16.

- Connect the motor IN- to io18, IN+ to io19.

![Img](../media/couj120.png)

#### 5.5.3.4 Test Code

Open `5_5_3_WiFi-HTML-Control-Buzzer-Fan.sb3`.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

![Img](../media/couj-00.png)

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

**Complete Code**

![Img](../media/KidsBlock-code19.png)

#### 5.5.3.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/abcouj0114.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can control the ON and OFF of the buzzer and fan on this web page.

![Img](../media/WiFi-HTML-Control-Buzzer-Fan.gif)
