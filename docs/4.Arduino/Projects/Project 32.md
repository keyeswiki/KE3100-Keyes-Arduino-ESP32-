### 4.5.6 APP Control Smart Farm

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause a short circuit or modules to be out of work. If batteries get wet, even explosion may occur. Do be extra careful! For younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

![Img](../media/cou121.png)

#### 4.5.6.1 Introduction

The APP management system is able to monitor multiple real-time index of the farm, such as temperature and humidity, pool water level, soil humidity, light intensity and rainfall.

Meanwhile, it also controls LED for lighting, water pump for irrigation, feed box for feeding, fan for adjusting temperature and humidity, and music playing.

![Img](../media/cou122.png)

These functions can be realized via an APP on your phone, facilitating farm management. For more intelligence, a buzzer also adopted as a music player.

#### 4.5.6.2 APP

Download the APP first.

![Img](../media/couapp1.png)

[📱 APP Download](https://docs.keyestudio.com/en/latest/docs/Download_Center/Download_Center.html#app-download). Find “**IOT farm**”.

![Img](../media/wyx4.png)

##### **Android**

[👇 Click to download](https://xiazai.keyesrobot.cn/APP/IOT farm.apk). Install.

![Img](../media/wxyx11.jpg)

##### **IOS**

Search  **IOT farm** in the APP Store and download it.

![Img](../media/XYZW11.png)

---------------

Open IOT farm APP and you will see:

![Img](../media/cou124.png)

#### 4.5.6.3 APP Function

A. When your phone and ESP32 board connect to the same WIFI, you only need to input IP address at upper-right corner to link them.

![Img](../media/cou126.png)

B. Displays the temperature value of the farm in real time.

![Img](../media/cou127.png)

C. Displays the air humidity value of the farm in real time.

![Img](../media/cou128.png)

D. Displays the soil humidity value of the farm in real time.

![Img](../media/cou129.png)

E. Displays the sun brightness value of the farm in real time.

![Img](../media/cou1210.png)

F. Displays the water level of the farm in real time.

![Img](../media/cou1211.png)

G. Displays the analog rainfall value of the farm in real time.

![Img](../media/cou1212.png)

H. Control LED.

![Img](../media/cou1213.png)

I. Control irrigation via water pump.

![Img](../media/cou1214.png)

J. Control the fan to adjust temperature.

![Img](../media/cou1215.png)

K. Control servo to open or close feed box.

![Img](../media/cou1216.png)

O. Control buzzer to play music.

![Img](../media/cou1217.png)

#### 4.5.6.4 Wiring Diagram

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

#### 4.5.6.5 Code Flow

![Img](../media/flo13.png)

#### 4.5.6.6 Test Code

Open `4_5_6_WiFi-APP-Smart-Farm.ino` in Arduino IDE.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

```c++
const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";
```

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

```c++
#include <Arduino.h>
#ifdef ESP32
#include <WiFi.h>
#elif defined(ESP8266)
#include <ESP8266WiFi.h>
#endif

#include <dht11.h>
#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>

#define DHT11PIN 17         
#define RAINWATERPIN 35    
#define LIGHTPIN 34        
#define WATERLEVELPIN 33  
#define SOILHUMIDITYPIN 32 
#define LEDPIN 27  
#define RELAYPIN 25  
#define SERVOPIN 26  
#define MotorPIN1 19 
#define MotorPIN2 18 
#define BUZZERPIN 16 

const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";
LiquidCrystal_I2C lcd(0x27, 16, 2);
WiFiServer server(80); 
dht11 DHT11;        
Servo myservo;       

String request;
String dataBuffer;
int Temperature;  
int Humidity;     
int SoilHumidity;  
int Light;        
int WaterLevel;   
int Rainwater;    

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  delay(1000);
  Serial.println("Connected to WiFi");
  Serial.print("WiFi NAME:");
  Serial.println(ssid);
  Serial.print("IP:");
  Serial.println(WiFi.localIP());

  lcd.init();
  lcd.backlight();
  //lcd.noBacklight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  pinMode(LEDPIN, OUTPUT);
  pinMode(RAINWATERPIN, INPUT);
  pinMode(LIGHTPIN, INPUT);
  pinMode(SOILHUMIDITYPIN, INPUT);
  pinMode(WATERLEVELPIN, INPUT);
  pinMode(RELAYPIN, OUTPUT);
  pinMode(MotorPIN1, OUTPUT);
  pinMode(MotorPIN2, OUTPUT);
  pinMode(BUZZERPIN, OUTPUT);
  delay(1000);

  myservo.attach(SERVOPIN);
  myservo.write(180);
  delay(1000);

  server.begin();
  ledcAttachChannel(BUZZERPIN, 1000, 8, 4);
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    Serial.println("New client connected");
    while (client.connected()) {
      if (client.available()) {
        request = client.readStringUntil('s');
        Serial.print("Received message: ");
        Serial.println(request);
      }
      getSensorsData();
      dataBuffer = "";
      dataBuffer += String(Temperature, HEX);
      dataBuffer += String(Humidity, HEX);
      dataBuffer += dataHandle(SoilHumidity);
      dataBuffer += dataHandle(Light);
      dataBuffer += dataHandle(WaterLevel);
      dataBuffer += dataHandle(Rainwater);
      client.print(dataBuffer);
      delay(500);

      if (request == "a") {
        digitalWrite(LEDPIN, HIGH);
      } else if (request == "A") {
        digitalWrite(LEDPIN, LOW);
      }
      else if (request == "b") {
        digitalWrite(RELAYPIN, HIGH);
        delay(400); 
        digitalWrite(RELAYPIN, LOW);
        delay(700);
      }
      else if (request == "c") {
        delay(800);
        digitalWrite(MotorPIN2, LOW);
        analogWrite(MotorPIN1, 100);
        delay(200);
      } else if (request == "C") {
        digitalWrite(MotorPIN2, LOW);
        analogWrite(MotorPIN1, 0);
      }
      else if (request == "d") {
        myservo.write(80);
        delay(1000);
      } else if (request == "D") {
        myservo.write(180);
        delay(1000);
      }
      else if (request == "e") {
        ledcWriteTone(BUZZERPIN, 262);
        delay(200);
        ledcWriteTone(BUZZERPIN, 294);
        delay(200);
        ledcWriteTone(BUZZERPIN, 330);
        delay(200);
        ledcWriteTone(BUZZERPIN, 349);
        delay(200);
        ledcWriteTone(BUZZERPIN, 392);
        delay(200);
        ledcWriteTone(BUZZERPIN, 440);
        delay(200);
        ledcWriteTone(BUZZERPIN, 494);
        delay(200);
        ledcWriteTone(BUZZERPIN, 0);
        delay(500);
      }
      request = "";
    }
    Serial.println("Client disconnected");
  }
}

void getSensorsData() {
  int chk = DHT11.read(DHT11PIN);
  Rainwater = analogRead(RAINWATERPIN);
  Light = analogRead(LIGHTPIN);
  SoilHumidity = analogRead(SOILHUMIDITYPIN) * 1.8;
  WaterLevel = analogRead(WATERLEVELPIN) * 1.8;
  Temperature = DHT11.temperature;
  Humidity = DHT11.humidity;
}

String dataHandle(int data) {
  int percentage = (data / 4095.0) * 100;
  percentage = percentage > 100 ? 100 : percentage;
  char hexString[3];
  sprintf(hexString, "%02X", percentage);
  return hexString;
}
```
#### 4.5.6.7 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/cou0114-1.jpg)

Open the APP and connect to this IP address (here it is 192.168.36.189, please modify it to your own address). 

![Img](../media/cou126.png)

Now you can control these modules on the APP. 

![Img](../media/WiFi-APP-Smart-Farm.gif)