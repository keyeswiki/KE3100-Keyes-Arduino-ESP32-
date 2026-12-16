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