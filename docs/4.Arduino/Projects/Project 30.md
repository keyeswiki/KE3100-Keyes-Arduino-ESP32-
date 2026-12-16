### 4.5.4 WiFi Read Data

#### 4.5.4.1 Introduction

Here we introduce you how to read and display the data of the photoresistor and steam sensor by ESP32 board and WIFI. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to read data of these modules. This project also covers the basic methods of network communication protocols, data visualization and system optimization.

#### 4.5.4.2 Working Principle

- ESP32 connects to local network through `WiFi.begin()`.

- Obtain the local IP address for client access.

- ESP32 creates an HTTP server through `WiFiServer`.

- When a client (such as a browser) accesses the IP address of the ESP32, the ESP32 generates an HTML page and emlays sensor data into the page.

- The web page displays sensor data through HTML and CSS.

- Refresh the page at regular intervals by JavaScript or update data in real time through AJAX requests.

#### 4.5.4.3 Wiring Diagram

- Connect the photoresistor to io34.

- Connect the steam sensor to io35.

![Img](../media/couj022.png)

#### 4.5.4.4 Code Flow

![Img](../media/flo11.png)

#### 4.5.4.5 Test Code

Open `4_5_4_WiFi-HTML-Read-Sensor.ino` in Arduino IDE.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

```c++
const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";
```

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

```c++
#include <WiFi.h>  
#include <WebServer.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD"; 
WebServer server(80); 

const int Steam_Pin = 35; 
const int Light_Pin = 34; 

void setup() {
  Serial.begin(9600); 
  delay(100);
  pinMode(Steam_Pin, INPUT); 
  pinMode(Light_Pin, INPUT); 

  Serial.println("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print("."); 
  }
  Serial.println("");
  delay(500);
  Serial.println("WiFi connected..!"); 
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP()); 
  
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  server.on("/", handle_OnConnect);   
  server.onNotFound(handle_NotFound); 

  server.begin();  
  Serial.println("HTTP server started"); 
}

void loop() {
  server.handleClient(); 
}

void handle_OnConnect() {
  int lightValue = analogRead(Light_Pin); 
  int steamValue = analogRead(Steam_Pin); 

  String htmlPage = "<!DOCTYPE html><html>\n";
  htmlPage += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  htmlPage += "<title>ESP32 Sensor Data</title>\n";
  htmlPage += "<meta http-equiv=\"refresh\" content=\"1\"> <!-- 自动刷新页面，每5秒刷新一次 -->\n";
  htmlPage += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  htmlPage += "body{margin-top: 50px; background-color: #f4f4f9;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
  htmlPage += "p {font-size: 20px;color: #444;margin-bottom: 10px;}\n";
  htmlPage += ".sensor-box { background-color: #fff; padding: 20px; border-radius: 8px; box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1); width: 300px; margin: 20px auto;}\n";
  htmlPage += ".sensor-title { font-size: 24px; font-weight: bold; color: #333; margin-bottom: 10px; }\n";
  htmlPage += ".sensor-value { font-size: 28px; color: #e74c3c; }\n";
  htmlPage += "</style>\n";
  htmlPage += "</head>\n";
  htmlPage += "<body>\n";
  htmlPage += "<h1>ESP32 Sensor Data</h1>\n";

  htmlPage += "<div class=\"sensor-box\">\n";
  htmlPage += "<div class=\"sensor-title\">Light Sensor Value:</div>\n";
  htmlPage += "<div class=\"sensor-value\">" + String(lightValue) + "</div>\n";
  htmlPage += "</div>\n";

  htmlPage += "<div class=\"sensor-box\">\n";
  htmlPage += "<div class=\"sensor-title\">Steam Sensor Value:</div>\n";
  htmlPage += "<div class=\"sensor-value\">" + String(steamValue) + "</div>\n";
  htmlPage += "</div>\n";

  htmlPage += "</body>\n";
  htmlPage += "</html>\n";

  server.send(200, "text/html", htmlPage);
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found"); 
}
```

#### 4.5.4.6 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/j0207.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can see the detected values of the sensors on this web page.

![Img](../media/WiFi-HTML-Read-Sensor.gif)
