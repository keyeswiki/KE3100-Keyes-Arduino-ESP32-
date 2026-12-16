### 5.5.2 WiFi Control LED

#### 5.5.2.1 Introduction

Here we introduce you how to control LED by ESP32 board and WIFI. This project covers ESP32 WIFI configuration, circuit design and how to remote control through programming. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to control LED by commands from web pages. Through the experiment, whether you are a beginner or an electronics enthusiast, you can master WIFI control ESP32, making your project more flexible and powerful in remote control.

#### 5.5.2.2 Working Principle

One of the most useful features of the ESP32 is its ability not only to connect to existing WiFi networks —— acting as a Web server, but also to create its own network —— allowing other devices to connect directly to it and access web pages. This is because the ESP32 can run in three modes: Station (STA) mode, Soft Access Point (AP) mode, and Station+AP mode.

- Station mode (active connection to the router as a WiFi device, also known as WiFi Client)
- AP mode (as an Access Point for other WiFi devices to connect to), also known as WiFi hotspot
- Station+AP mode (ESP32 connects to the router and is also a hotspot for other WiFi devices to connect)

All WiFi programming projects must configure the WiFi operating mode before using it. In this projec, we will learn the Station mode of the ESP32.

In Station mode, the ESP32 connects to an existing WiFi network (a network created by a wireless router).

When the ESP32 selects Station mode, it acts as a WiFi client and can connect to the router network to communicate with other devices on the router through a WiFi connection. As shown below, the mobile device (smartphone/tablet) and PC are connected to the same router, so the ESP32 is able to communicate with them.

![j205](../media/j205.png)

In this mode, the ESP32 gets its IP address from the wireless router it is connected to. By using this IP address, it can set up a Web server and serve web pages to all connected devices on the WiFi network.

Note: This can only work in one LAN, that is, if the wifi of your control terminal is not consistent with that of your development board, the control page of the Web server cannot be accessed.

#### 5.5.2.3 Wiring Diagram

- Connect the LED to io27.

![Img](../media/couj1.png)

#### 5.5.2.4 Test Code

Open `5_5_2_WiFi-HTML-Control-LED.sb3`.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

![Img](../media/couj-00.png)

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

**Complete Code**

![Img](../media/KidsBlock-code18.png)

#### 5.5.2.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect. 

![Img](../media/abcouj0114.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can control the ON and OFF of the LED on this web page.

![Img](../media/WiFi-HTML-Control-LED.gif)

#### 5.5.2.6 Code Explanation

Create a web page and add a button component label named **LED** to the web page, and set it to the “Button” type. Press the button once and the LED will light up. Press the button again and the LED will go off.

![Img](../media/b40.png)

![Img](../media/b40-1.png)

The methods for adding other components are similar as well.