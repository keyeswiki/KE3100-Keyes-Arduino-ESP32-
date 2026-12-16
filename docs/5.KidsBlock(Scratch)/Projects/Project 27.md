### 5.5.1 WIFI Web Page Display

#### 5.5.1.1 Introduction

ESP32 board is equipped with Wi-Fi(2.4G) and Bluetooth(4.2), which enable it to easily connect to WiFi and communicate with other devices on the network. What’s more, web pages can be displayed in browsers via ESP32, such as show “Hello, Keyes!”.

![img](../media/cou111.png)

#### 5.5.1.2 Working Principle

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

For wifi details, please refer to: https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_wifi.html

ESPRESSIF official website: https://www.espressif.com.cn/en/home

![img](../media/cou112.png)

#### 5.5.1.3 Connection

![a36](../media/a36.png)

#### 5.5.1.4 Test Code

Open `5_5_1_WiFi-HTML-String.sb3`.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

![Img](../media/couj-00.png)

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

**Code Blocks**

① **WIFI**

![Img](../media/WiFi0.png)

This block initialize wifi module. You need to set the name and passwords of your wifi.

![Img](../media/WiFi1.png)

This block reads the IP address after esp32 connecting to wifi.

![Img](../media/WiFi2.png)

This block initalizes WiFi client.

![Img](../media/WiFi3.png)

WiFi is not connected to the client.

![Img](../media/WiFi4.png)

WiFi sends data.

![Img](../media/WiFi5.png)

WiFi reads data.

![Img](../media/WiFi6.png)

② **Web Editor PRO**

![Img](../media/web-editing0.png)

Update the component, including its component label, component unit, component type, component ID and value.

![Img](../media/web-editing1.png)

| Component type |         Supported data type         |
| :------------: | :---------------------------------: |
|  temperature   |     `int` . `float` . `String`      |
|    humidity    |     `int` . `float` . `String`      |
|     energy     |     `int` . `float` . `String`      |
|  progress bar  |           `int` . `float`           |
|      tags      | `int` . `bool` . `float` . `String` |

![Img](../media/web-editing1-1.png)

There can be many of the same type of component. When there are different ID numbers, multiple components of the same type will be displayed.

This block sets the status component, component label, component icon, component ID and value.

![Img](../media/web-editing2.png)

This block updates the chart header, with its component type, bar, component ID, data source and data source Y corresponding one by one.

![Img](../media/web-editing4.png)

This block updates the component, with its component label, component type, component ID and value corresponding one by one.

![Img](../media/web-editing5.png)

This block acquires component values, and its component labels, component types and component ID corresponding one by one.

![Img](../media/web-editing3.png)

![Img](../media/web-editing3-1.png)

It acquires the joystick value, with its component label, component type, component ID and the returned x and y corresponding one by one.

![Img](../media/web-editing6.png)

It sets the web page title.

![Img](../media/web-editing7.png)

It sets the access username and password.

![Img](../media/web-editing8.png)

It adds pages and page ID.

![Img](../media/web-editing9.png)

It adds statistical information, with its statistical labels, values and ids corresponding one by one.

![Img](../media/web-editing10.png)

It sets the component page, where the component type, component ID and page ID corresponding one by one.

![Img](../media/web-editing11.png)

**Complete Code**

![Img](../media/KidsBlock-code17.png)

#### 5.5.1.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/abcouj0114.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can see “Hello, Keyes!” on the web page.

![Img](../media/cou115.png)

#### 5.5.1.6 Code Explanation

(1) First, connect to the WiFi hotspot, enter your WiFi name and password. Then, the ESP32 connects to the WiFi, and the assigned IP address is shown on the serial monitor and the LCD display.

![Img](../media/b38.png)

(2) Create a web page and add a component label named “Hello, Keyes!” on it. 

![Img](../media/b39.png)

![Img](../media/b39-1.png)