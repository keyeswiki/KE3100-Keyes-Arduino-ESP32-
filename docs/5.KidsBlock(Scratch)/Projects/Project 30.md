### 5.5.4 WiFi Read Data

#### 5.5.4.1 Introduction

Here we introduce you how to read and display the data of the photoresistor and steam sensor by ESP32 board and WIFI. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to read data of these modules. This project also covers the basic methods of network communication protocols, data visualization and system optimization.

#### 5.5.4.2 Working Principle

- ESP32 connects to local network through `WiFi.begin()`.

- Obtain the local IP address for client access.

- ESP32 creates an HTTP server through `WiFiServer`.

- When a client (such as a browser) accesses the IP address of the ESP32, the ESP32 generates an HTML page and emlays sensor data into the page.

- The web page displays sensor data through HTML and CSS.

- Refresh the page at regular intervals by JavaScript or update data in real time through AJAX requests.

#### 5.5.4.3 Wiring Diagram

- Connect the photoresistor to io34.

- Connect the steam sensor to io35.

![Img](../media/couj022.png)

#### 5.5.4.4 Code Flow

![Img](../media/flo11.png)

#### 5.5.4.5 Test Code

Open `5_5_4_WiFi-HTML-Read-Sensor.sb3`.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

![Img](../media/couj-00.png)

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

**Complete Code**

![Img](../media/KidsBlock-code20.png)

#### 5.5.4.6 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/abcouj0114.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can see the detected values of the sensors on this web page.

![Img](../media/WiFi-HTML-Read-Sensor.gif)

#### 5.5.4.7 Code Explanation

Detect the light intensity and rain volume every 0.2 seconds.

![Img](../media/b43.png)

![Img](../media/b43-1.png)