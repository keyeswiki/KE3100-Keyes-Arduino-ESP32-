### 4.5.2 WiFi Control LED

#### 4.5.2.1 Introduction

Here we introduce you how to control LED by ESP32 board and WIFI. This project covers ESP32 WIFI configuration, circuit design and how to remote control through programming. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to control LED by commands from web pages. Through the experiment, whether you are a beginner or an electronics enthusiast, you can master WIFI control ESP32, making your project more flexible and powerful in remote control.

#### 4.5.2.2 Working Principle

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

#### 4.5.2.3 Wiring Diagram

- Connect the LED to io27.

![Img](../media/couj1.png)

#### 4.5.2.4 Test Code

Open `4_5_2_WiFi-HTML-Control-LED.ino` in Arduino IDE.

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

uint8_t LED_Pin = 27; 
bool LED_State = false; 

void setup() {
  Serial.begin(9600); 
  delay(100);
  pinMode(LED_Pin, OUTPUT);
 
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
  server.on("/LED_ON", handle_LED_ON); 
  server.on("/LED_OFF", handle_LED_OFF); 
  server.onNotFound(handle_NotFound); 

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  if (LED_State) {
    digitalWrite(LED_Pin, HIGH); 
  } else {
    digitalWrite(LED_Pin, LOW); 
  }
}

void handle_OnConnect() {
  LED_State = false;
  Serial.println("GPIO27 Status: OFF");
  server.send(200, "text/html", SendHTML(LED_State));
}

void handle_LED_ON() {
  LED_State = true; 
  Serial.println("GPIO27 Status: ON"); 
  server.send(200, "text/html", SendHTML(LED_State));
}

void handle_LED_OFF() {
  LED_State = false;
  Serial.println("GPIO27 Status: OFF"); 
  server.send(200, "text/html", SendHTML(LED_State)); 
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found"); 
}

String SendHTML(uint8_t LEDState) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>LED Control</title>\n";
  ptr += "<style>html {font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
  ptr += ".button {display: block;width: 80px;background-color: #3498db;border: none;color: white;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #3498db;}\n";
  ptr += ".button-on:active {background-color: #2980b9;}\n";
  ptr += ".button-off {background-color: #34495e;}\n";
  ptr += ".button-off:active {background-color: #2c3e50;}\n";
  ptr += "p {font-size: 14px;color: #888;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<h1>ESP32 Web Server</h1>\n";
  ptr += "<h3>Using Station(STA) Mode</h3>\n";

  if (LEDState) {
    ptr += "<p>LED State: ON</p><a class=\"button button-off\" href=\"/LED_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>LED State: OFF</p><a class=\"button button-on\" href=\"/LED_ON\">ON</a>\n";
  }

  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;
}
```

#### 4.5.2.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/j0207.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can control the ON and OFF of the LED on this web page.

![Img](../media/WiFi-HTML-Control-LED.gif)

#### 4.5.2.6 Code Explanation

(1) Inport libraries.

```c++
#include <WiFi.h>
#include <WebServer.h>
```

(2) Set your wifi ID and passwords.

```c++
/* Put your SSID & Password */
const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";
```

(3) Create an object of the `WebServer` library so that its  functions can be accessed. The constructor of this object takes the port that the server will listen on as a parameter. Since HTTP uses port 80  by default, this value will be used. This allows us to connect to the  server without needing to specify the port in the URL.

```c++
WebServer server(80);  // Create a Web server object that listens on port 80
```

(4) Declare the GPIO pins of the ESP32 that the LED is connected to, as well as their initial state.

```c++
uint8_t LED_Pin = 27;    // Green LED connected to GPIO17
bool LED_State = false;  // State of green LED, initially off
```

(5) In the `setup()` function, we configure the ESP32 Web server to Station mode. First, we establish a serial baud rate for debugging  serial connection and configure the GPIO pin as OUTPUT.

```c++
  Serial.begin(9600);         // Initialize serial communication at 9600 baud rate
  delay(100);                // Delay 100 milliseconds
  pinMode(LED_Pin, OUTPUT);  // Set GPIO27 to output mode
```
(6) Print the name of the Wi-Fi being connected to via serial, and use the `WiFi.begin()` function to join an existing network.

```c++
  Serial.println("Connecting to ");
  Serial.println(ssid);  // Print the name of Wi-Fi being connected to

  // Connect to Wi-Fi network
  WiFi.begin(ssid, password);
```

(7) When the ESP32 attempts to connect to the network, we can use the `WiFi.status()` function to check the connection status.

```c++
  // Check if Wi-Fi connection is successful
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");  // Print a dot every second to indicate connecting
  }
```

(8) Once connected to the network, the `WiFi.localIP()` function is used to print the IP address of the ESP32.

```c++
  Serial.println("");
  delay(500);
  Serial.println("WiFi connected..!");  // Wi-Fi connection successful
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());  // Print the assigned IP address
```

(9) To handle incoming HTTP requests, we must specify which code should  be executed when accessing specific URLs. For this, we use the `.on()` method. This method takes two parameters: a relative URL path and the  name of the function to execute when that URL is accessed.

For  example, the first line of the code snippet below indicates that when  the server receives an HTTP request on the root (/) path, it will call  the `handle_OnConnect()` function. It's important to note  that the specified URL is a relative path. Similarly, we must specify  additional URLs to handle the two states of the LED.

```c++
  // Set handler functions for different URL paths
  server.on("/", handle_OnConnect);            // Root path, initialization page
  server.on("/LED_ON", handle_LED_ON);        // Red light on
  server.on("/LED_OFF", handle_LED_OFF);      // Red light off
```

(10) If the client requests a URL that hasn't been specified using `server.on()`, we haven't specified what the server should serve. It should give a 404 error (Page Not Found) as a response. For this, we use the `server.onNotFound()`.

```c++
  server.onNotFound(handle_NotFound);        // Handle paths not found
```

(11) To start the server, we call the `begin()` of the server object.

```c++
  server.begin();                         // Start the Web server
  Serial.println("HTTP server started");  // Print server startup information
```

(12) The actual incoming HTTP requests are handled in the `loop()` function. For this, we use the `handleClient()` method of the server object. We also change the state of the LED based on the request.

```c++
void loop() {
  server.handleClient();  // Handle client requests
  if (LED_State) {
    digitalWrite(LED_Pin, HIGH);  // If LED is on, output high level to light up LED
  } else {
    digitalWrite(LED_Pin, LOW);  // Otherwise output low level to turn off LED
  }
}
```

(13) We must write the `handle_OnConnect()` function, which was previously attached to the root (/) URL using `server.on`. We start this function by setting the LED state to false (initial state of LED) and printing it on the serial monitor. The send method is used  to respond to HTTP requests. Although this method can be called with  many different parameters, the simplest form requires HTTP response  code, content type, and content. The first parameter passed to the send  method is code 200 (one of the HTTP status codes), which corresponds to  an OK response. Then the content type is specified as "**text/html**", and finally the `SendHTML()` custom function is passed, which generates a dynamic HTML page with the LED status.

```c++
// Handle root path request, display initial page
void handle_OnConnect() {
  LED_State = false;                                    // Initially LED is off
  Serial.println("GPIO27 Status: OFF");                // Print LED status
  server.send(200, "text/html", SendHTML(LED_State));  // Return initial HTML page
}
```

(14) Three functions are written to handle LED on/off requests and 404 error page.

```c++
// Handle LED on request
void handle_LED_ON() {
  LED_State = true;   // Set red LED state to on
  Serial.println("GPIO27 Status: ON");  // Print LED status
  server.send(200, "text/html", SendHTML(LED_State));  // Return updated HTML page
}

// Handle green light off request
void handle_LED_OFF() {
  LED_State = false;      // Set red LED state to off
  Serial.println("GPIO27 Status: OFF");   // Print LED status
  server.send(200, "text/html", SendHTML(LED_State));  // Return updated HTML page
}

// Handle paths not found
void handle_NotFound() {
  server.send(404, "text/plain", "Not found");  // Return 404 error
}
```

(15) Display HTML webpage. When the ESP32 Web server receives a request from a web client, the `SendHTML()` function generates a web page. It simply concatenates HTML code into a long string and then returns it to the `server.send()` function we discussed earlier. This function uses the LED state as a  parameter to dynamically generate HTML content. The first text you  should send is always the **<!DOCTYPE> declaration**, which indicates that we are sending HTML code.

```c++
// Generate HTML page to display LED status and control buttons
String SendHTML(uint8_t LEDState) {
  String ptr = "<!DOCTYPE html> <html>\n";
```

(16) The **<meta> viewport element** makes the webpage responsive, ensuring it looks good on all devices. The title tag determines the title of the page.

```c++
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>LED Control</title>\n";
```


(17) Design webpage style. Next we use CSS to design the buttons and overall appearance of the webpage. We chose the Helvetica font and defined the  displayed content as inline-block, center-aligned.

```c++
  ptr += "<style>html {font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
```

(18) The next code sets the colors, fonts, and margins around the body, H1, H3, and p tags.

```c++
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;} h3 {color: #444444;margin-bottom: 50px;}\n";
```

(19) These buttons can also be styled using properties like color, size, margins, etc. The **:active selector** changes the appearance of the button when it's clicked.

```c++
  ptr += ".button {display: block;width: 80px;background-color: #3498db;border: none;color: white;padding: 13px 30px;text-decoration: none;font-size: 25px;margin: 0px auto 35px;cursor: pointer;border-radius: 4px;}\n";
  ptr += ".button-on {background-color: #3498db;}\n";
  ptr += ".button-on:active {background-color: #2980b9;}\n";
  ptr += ".button-off {background-color: #34495e;}\n";
  ptr += ".button-off:active {background-color: #2c3e50;}\n";
```

(20) Set the title of the webpage. You can change this text to anything that fits your application.

```c++
  ptr +="<h1>ESP32 Web Server</h1>\n";
    ptr +="<h3>Using Station(STA) Mode</h3>\n";
```

(21) Display buttons and corresponding status. The if statement is used to dynamically update the buttons and LED status.

```c++
 if (LEDState) {
    ptr += "<p>LED State: ON</p><a class=\"button button-off\" href=\"/LED_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>LED State: OFF</p><a class=\"button button-on\" href=\"/LED_ON\">ON</a>\n";
  }
```
