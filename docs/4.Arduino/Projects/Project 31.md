### 4.5.5 WIFI Control Smart Farm

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause a short circuit or modules to be out of work. If batteries get wet, even explosion may occur. Do be extra careful! For younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

![Img](../media/cout11.png)

#### 4.5.5.1 Introduction

Here we will provide you with a detailed introduction on how to use the ESP32 board to implement a WiFi web control smart farm management system, including soil moisture sensor, water level sensor, XHT11 temperature and humidity sensor, steam sensors, relays, water pump modules, photoresistor, LED module, fan, and servo motor. This project includes ESP32 WiFi configuration, web  page setup, and remote monitoring and control by programming. Whether you are an IoT  beginner or an experienced developer, this project will help you master the development of ESP32 WiFi web remote monitoring and control system.

#### 4.5.5.2 Wiring Diagram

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

#### 4.5.5.3 Code Flow

![Img](../media/flo12.png)

#### 4.5.5.4 Test Code

Open `4_5_5_WiFi-HTML-Smart-Farm.ino` in Arduino IDE.

⚠️ Tip 1: In this code, you need to replace `REPLACE_WITH_YOUR_SSID` and `REPLACE_WITH_YOUR_PASSWORD` with your Wi-Fi name and password.

```c++
const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";
```

⚠️Tip 2: Please ensure that the WiFi name and password in the code are the same as those connected to your computer, mobile phone/tablet, ESP32 board and router. They must be within the same local area network (WiFi).

⚠️Tip 3: The WiFi must be of 2.4Ghz frequency; otherwise, the ESP32 cannot connect to WiFi.

```c++
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LiquidCrystal_I2C.h>
#include <dht11.h>
#include <ESP32Servo.h>

#define DHT11PIN        17 
#define LEDPIN          27  
#define SERVOPIN        26  
#define MotorPIN1       19  
#define MotorPIN2       18 
#define STEAMPIN        35 
#define LIGHTPIN        34  
#define SOILHUMIDITYPIN 32 
#define WATERLEVELPIN   33  
#define RELAYPIN        25 
#define BUZZERPIN       16  

dht11 DHT11;
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo myservo; 

const char* ssid = "REPLACE_WITH_YOUR_SSID"; 
const char* password = "REPLACE_WITH_YOUR_PASSWORD";

WebServer server(80);

static int A = 0;
static int B = 0;
static int C = 0;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML>
<html>
<title>TEST HTML ESP32</title>
<head>
  <meta charset="utf-8">
  <style>
    html, body {
      margin: 0;
      width: 100%;
      height: 100%;
      display: flex;
      justify-content: center;
      align-items: center;
      flex-direction: column;
      background-color: #f0f0f0;
    }

    .btn {
      display: flex;
      justify-content: center; 
      gap: 10px; 
      width: 320px; 
      flex-wrap: wrap;
      margin-bottom: 20px;  
    }

    .btn button {
      width: 70px; 
      height: 70px; 
      border: none;
      font-size: 16px;
      color: #fff;
      background-color: #89e689;
      cursor: pointer;
    }

    .btn button:active {
      top: 2px;
    }

    #dht {
      text-align: center;  
      width: 320px; 
      color: #fff;
      background-color: #47a047;
      font-size: 18px; 
      padding: 10px;
      border-radius: 10px; 
      box-sizing: border-box;
      margin-bottom: 10px;
    }

  </style>
</head>
<body>

  <!-- Display area for sensor data -->
  <div id="dht"></div>

  <!-- Button row -->
  <div class="btn">
    <button id="btn-led" onclick="setLED()">LED</button>
    <button id="btn-fan" onclick="setFan()">Fan</button>
    <button id="btn-feeding" onclick="setFeeding()">Feed</button>
    <button id="btn-watering" onclick="setWatering()">Water Pump</button>
    <button id="btn-music" onclick="setmusic()">Music</button>
  </div>

  <script>
    function setLED() {
      var payload = "A"; 
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/set?value=" + payload, true);
      xhr.send();
    }
    function setFan() {
      var payload = "B"; 
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/set?value=" + payload, true);
      xhr.send();
    }
    function setFeeding() {
      var payload = "C"; 
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/set?value=" + payload, true);
      xhr.send();
    }
    function setWatering() {
      var payload = "D"; 
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/set?value=" + payload, true);
      xhr.send();
    }
    function setmusic() {
      var payload = "E"; 
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/set?value=" + payload, true);
      xhr.send();
    }

    setInterval(function () {
      var xhttp = new XMLHttpRequest();
      xhttp.onreadystatechange = function () {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("dht").innerHTML = this.responseText;
        }
      };
      xhttp.open("GET", "/dht", true);
      xhttp.send();
    }, 1000)
  </script>

</body>
</html>

)rawliteral";

String Merge_Data(void) {
  String dataBuffer;
  String Humidity;
  String Temperature;
  String Steam;
  String Light;
  String SoilHumidity;
  String WaterLevel;
  
  int chk = DHT11.read(DHT11PIN);
  
  Steam = String(analogRead(STEAMPIN) / 4095.0 * 100);
  Light = String(analogRead(LIGHTPIN));
  int shvalue = analogRead(SOILHUMIDITYPIN) / 4095.0 * 100 * 2.3;
  shvalue = shvalue > 100 ? 100 : shvalue;
  SoilHumidity = String(shvalue);
  int wlvalue = analogRead(WATERLEVELPIN) / 4095.0 * 100 * 2.5;
  wlvalue = wlvalue > 100 ? 100 : wlvalue;
  WaterLevel = String(wlvalue);
  Temperature = String(DHT11.temperature);
  Humidity = String(DHT11.humidity);
  
  dataBuffer += "<p>";
  dataBuffer += "<h1>Sensor Data</h1>";
  dataBuffer += "<b>Temperature: </b><b>" + Temperature + "</b><b>℃</b><br/>";
  dataBuffer += "<b>Humidity: </b><b>" + Humidity + "</b><b>%RH</b><br/>";
  dataBuffer += "<b>Water Level: </b><b>" + WaterLevel + "</b><b>%</b><br/>";
  dataBuffer += "<b>Rain Volume: </b><b>" + Steam + "</b><b>%</b><br/>";
  dataBuffer += "<b>Brightness: </b><b>" + Light + "</b><br/>";
  dataBuffer += "<b>Soil Humidity: </b><b>" + SoilHumidity + "</b><b>%</b><br/>";
  dataBuffer += "</p>";

  return dataBuffer;
}

void Config_Callback() {
  if (server.hasArg("value")) {
    String HTTP_Payload = server.arg("value");
    Serial.printf("[%lu]%s\r\n", millis(), HTTP_Payload.c_str());

    if (HTTP_Payload == "A") {
      if (A) {
        digitalWrite(LEDPIN, LOW);
        A = 0;
      } else {
        digitalWrite(LEDPIN, HIGH);
        A = 1;
      }
    }

    if (HTTP_Payload == "B") {
      if (B) {
        digitalWrite(MotorPIN1, LOW);
        digitalWrite(MotorPIN2, LOW);
        B = 0;
      } else {
        delay(500);
        digitalWrite(MotorPIN1, HIGH);
        digitalWrite(MotorPIN2, LOW);
        delay(500);
        B = 1;
      }
    }

    if (HTTP_Payload == "C") {
      if (C) {
        myservo.write(180);
        delay(1000);
        C = 0;
      } else {
        myservo.write(80);
        delay(1000);
        C = 1;
      }
    }

    if (HTTP_Payload == "D") {
      digitalWrite(RELAYPIN, HIGH);
      delay(400);
      digitalWrite(RELAYPIN, LOW);
      delay(700);
    }
    if (HTTP_Payload == "E") {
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
  }
  server.send(200, "text/plain", "OK");
}

void notFound() {
  server.send(404, "text/plain", "Not found");
}

void setup() {
  Serial.begin(9600);
  
  WiFi.begin(ssid, password);
  while (!WiFi.isConnected()) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("WiFi connected..!");
  Serial.println("Got IP: ");
  Serial.println(WiFi.localIP());

  pinMode(LEDPIN, OUTPUT);
  pinMode(STEAMPIN, INPUT);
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

  ledcAttachChannel(BUZZERPIN, 1000, 8, 4);
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IP:");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", index_html);
  });

  server.on("/dht", HTTP_GET, []() {
    server.send(200, "text/plain", Merge_Data().c_str());
  });

  server.on("/set", HTTP_GET, Config_Callback);
  server.onNotFound(notFound);

  server.begin();
}

void loop() {
  server.handleClient();
}
```

#### 4.5.5.5 Test Result

⚠️**The mobile phone/tablet, computer, ESP32 board must be connected to the same Wi-Fi; otherwise, they will not be able to access the control page. When working with Wi-Fi, the ESP32 board consumes much power so requires an external DC power supply. If the power demand is not met, the board will keep resetting, causing the code to fail to run.**

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor and the LCD will both show the IP address. If they not, press the reset button and re-connect.

![Img](../media/cou0114-2.png)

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