### 4.5.3 WiFi Control Buzzer and Fan

#### 4.5.3.1 Introduction

Here we introduce you how to control buzzer and fan by ESP32 board and WIFI. This project covers ESP32 WIFI configuration, circuit design and how to remote control through programming. With this project, you can learn how to set ESP32 as a WIFI Access Point (AP) and connect to an existing network, so as to control these modules by commands from web pages. Through the experiment, whether you are a beginner or an electronics enthusiast, you can master WIFI control ESP32, making your project more flexible and powerful in remote control.

#### 4.5.3.2 Working Principle

Let’s assume the ESP32 IP address is 192.168.XX.XX. Here is how it works:

When you enter 192.168.XX.XX in the web browser’s search box, search and navigate to the webpage. The browser sends a request to the ESP32, and  the ESP32 responds with a webpage that contains on/off buttons for  controlling the buzzer and on/off buttons for the fan.

When you click the ON button on the webpage (Buzzer State OFF), the buzzer sounds and responds to the control webpage; when you click the OFF button on the webpage (Buzzer State ON), the buzzer does not sound and  responds to the control webpage.

Similarly, when you click the ON button on the webpage (Motor State OFF), the fan rotates and responds to the control webpage; when you click the OFF button on the webpage (Motor State ON), the fan does not rotate and responds to the control webpage.

#### 4.5.3.3 Wiring Diagram

- Connect the passive buzzer to io16.

- Connect the motor IN- to io18, IN+ to io19.

![Img](../media/couj120.png)

#### 4.5.3.4 Test Code

Open `4_5_3_WiFi-HTML-Control-Buzzer-Fan.ino` in Arduino IDE.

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
uint8_t buzzer_Pin = 16;   
bool Buzzer_State = false; 

uint8_t motor_Pin1 = 19; 
uint8_t motor_Pin2 = 18;  
bool Motor_State = false; 

void setup() {
  Serial.begin(9600);        
  delay(100);                   
  pinMode(buzzer_Pin, OUTPUT);  
  pinMode(motor_Pin1, OUTPUT);  
  pinMode(motor_Pin2, OUTPUT); 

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
  server.on("/Buzzer_ON", handle_Buzzer_ON);  
  server.on("/Buzzer_OFF", handle_Buzzer_OFF);
  server.on("/Motor_ON", handle_Motor_ON);   
  server.on("/Motor_OFF", handle_Motor_OFF);  
  server.onNotFound(handle_NotFound);      

  server.begin();                       
  Serial.println("HTTP server started");  
}

void loop() {
  server.handleClient();  
  if (Buzzer_State) {
    digitalWrite(buzzer_Pin, HIGH);  
    delay(1);
    digitalWrite(buzzer_Pin, LOW); 
    delay(1);
  } else {
    digitalWrite(buzzer_Pin, LOW);  
  }
  if (Motor_State) {
    analogWrite(motor_Pin1, 70);  
    analogWrite(motor_Pin2, 0);
  } else {
    analogWrite(motor_Pin1, 0);
    analogWrite(motor_Pin2, 0); 
  }
}

void handle_OnConnect() {
  Buzzer_State = false;  
  Motor_State = false;  
  Serial.println("GPIO16 Status: OFF | GPIO18 Status: OFF | GPIO19 Status: OFF");  
  server.send(200, "text/html", SendHTML(Buzzer_State, Motor_State)); 
}

void handle_Buzzer_ON() {
  Buzzer_State = true;   
  Serial.println("GPIO16 Status: ON");  
  server.send(200, "text/html", SendHTML(Buzzer_State, Motor_State)); 
}

void handle_Buzzer_OFF() {
  Buzzer_State = LOW;    
  Serial.println("GPIO16 Status: OFF"); 
  server.send(200, "text/html", SendHTML(Buzzer_State, Motor_State)); 
}

void handle_Motor_ON() {
  Motor_State = true; 
  Serial.println("GPIO18 Status: ON | GPIO19 Status: ON"); 
  server.send(200, "text/html", SendHTML(Buzzer_State, Motor_State)); 
}

void handle_Motor_OFF() {
  Motor_State = false; 
  Serial.println("GPIO18 Status: OFF | GPIO19 Status: OFF");
  server.send(200, "text/html", SendHTML(Buzzer_State, Motor_State)); 
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not found"); 
}

String SendHTML(uint8_t BuzzerState, uint8_t MotorState) {
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>Buzzer-Motor Control</title>\n";
  ptr += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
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

  if (BuzzerState) {
    ptr += "<p>Buzzer State: ON</p><a class=\"button button-off\" href=\"/Buzzer_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>Buzzer State: OFF</p><a class=\"button button-on\" href=\"/Buzzer_ON\">ON</a>\n";
  }

  if (MotorState) {
    ptr += "<p>Motor State: ON</p><a class=\"button button-off\" href=\"/Motor_OFF\">OFF</a>\n";
  } else {
    ptr += "<p>Motor State: OFF</p><a class=\"button button-on\" href=\"/Motor_ON\">ON</a>\n";
  }

  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;
}
```

#### 4.5.3.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/j0207.png)

![Img](../media/cou0114-1.jpg)

Visit this IP address in a browser (here it is 192.168.36.189, please modify it to your own address).

![Img](../media/webpag.png)

And you can control the ON and OFF of the buzzer and fan on this web page.

![Img](../media/WiFi-HTML-Control-Buzzer-Fan.gif)