### 4.4.12 Voice Control Smart Farm

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit to disturb normal operations but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 4.4.12.1 Introduction

![Img](../media/cou1210.jpg)

In this project experiment, we control all sensor modules through the ESP32 board, and conduct real-time voice announcements of the temperature and humidity, water level in the pool, soil humidity, light intensity, distance and rainfall volume of the smart farm. Meanwhile, it can control LED for lighting, water pump for irrigation, feed box for feeding, and motor for cooling down and music playback, etc.

![Img](../media/cou122.png)

#### 4.4.12.2 Wiring Diagram

⚠️ **You do not need to disassemble the smart farm and re-connect the module. Here this disgram will be convenient for you to program and write code.**

| # |      Module      |      ESP32 board S pin      | ESP32 board V pin | ESP32 board G pin |
| :--: | :------------------:  | :------------------------: |:---------------: |:---------------: |
|  1   |         fan         |    io18(IN-) \| io19(IN+)     |        V         |         G        |
|  2   |      ultrasonic module      |    io14(TRIG) \| io13(ECHO)    |        V         |         G        |
|  3   |      LCD1602 module      |  I2C（SDA(io21) \| SCL(io22)） |        V         |         G        |
|  4   | XHT11temperature<br />and humidity sensor |            io17             |        V         |         G        |
|  5   |      steam sensor      |            io35             |        V         |         G        |
|  6   |      photoresistor      |            io34             |        V         |         G        |
|  7   |        servo        |            io26             |        V         |         G        |
|  8   |      passive buzzer      |            io16             |        V          |         G        |
|  9   |       LED          |            io27             |        V         |          G       |
|  10  |      water level sensor      |            io33             |        V         |          G        |
|  11  |     soil humidity sensor     |            io32             |        V         |          G        |
|  12  |      relay and water pump    |            io25             |        V         |          G        |
|  13  |  Intelligent voice module    |    io23(RXD) \| io5(TXD)    |        V         |          G        |

#### 4.4.12.3 Code Flow

![Img](../media/flo55.png)

#### 4.4.12.4 Test Code

Open `4_4_12_Voice-Controll-Smart-Farm.ino` in Arduino IDE.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

```c++
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h> 
#include <dht11.h> 
Servo myservo; 
const int PhotoresistorPin = 34;
const int LED_PIN = 27;  
const int SteamPin = 35; 
const int BuzzerPin = 16;
const int MotorPin1 = 19;
const int MotorPin2 = 18;
const int TrigPin = 14;
const int EchoPin = 13; 
const int ServoPin = 26; 
const int DHT11PIN = 17;
const int SoilHumidityPin = 32;
const int WaterLevelPin = 33;
const int RelayPin = 25;
const int RX_PIN = 23;
const int TX_PIN = 5;

SoftwareSerial mySerial(RX_PIN, TX_PIN); 
LiquidCrystal_I2C lcd(0x27, 16, 2);
dht11 DHT11;

const int LED_OFF = 0;
const int LED_DIM = 50;
const int LED_MEDIUM = 150;
const int LED_BRIGHT = 255;

volatile int yuyin;
volatile int ReadValue;
volatile double AnalogValue;
volatile int Value1;
volatile int distance;
volatile int duration;
volatile int Temperature;
volatile int Humidity;
volatile double Soilhum;
volatile int Waterlevel;
volatile int Value2;

#define UART_SEND_MAX      32
#define UART_MSG_HEAD_LEN  2
#define UART_MSG_FOOT_LEN  2

#define U_MSG_bozhensgshu      1
#define U_MSG_boxiaoshu      2
#define U_MSG_bobao1      3
#define U_MSG_bobao2      4
#define U_MSG_bobao3      5
#define U_MSG_bobao4      6
#define U_MSG_bobao5      7
#define U_MSG_bobao6      8
#define U_MSG_bobao7      9
#define U_MSG_bobao8      10
#define U_MSG_bobao9      11
#define U_MSG_bobao10      12
#define U_MSG_bobao11      13
#define U_MSG_bobao12      14
#define U_MSG_bobao13      15
#define U_MSG_bobao14      16
#define U_MSG_bobao15      17
#define U_MSG_bobao16      18
#define U_MSG_bobao17      19
#define U_MSG_bobao18      20

typedef union {
  double d_double;
  int d_int;
  unsigned char d_ucs[8];
  char d_char;
  unsigned char d_uchar;
  unsigned long d_long;
  short d_short;
  float d_float;}uart_param_t;

void _uart_send_impl(unsigned char* buff, int len) {
  for(int i=0;i<len;i++){
    mySerial.write (*buff++);
  }
}

const unsigned char g_uart_send_foot[] = {
  0x55, 0xaa
};

void _int16_to_int32(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = (value >> 15) & 1;
  unsigned long v = value;
  if (sign)
    v = 0xFFFF0000 | value;
  uart_param_t p;  p.d_long = v;
  param->d_ucs[0] = p.d_ucs[0];
  param->d_ucs[1] = p.d_ucs[1];
  param->d_ucs[2] = p.d_ucs[2];
  param->d_ucs[3] = p.d_ucs[3];
}

void _float_to_double(uart_param_t* param) {
  if (sizeof(int) >= 4)
    return;
  unsigned long value = param->d_long;
  unsigned long sign = value >> 31;
  unsigned long M = value & 0x007FFFFF;
  unsigned long e =  ((value >> 23 ) & 0xFF) - 127 + 1023;
  uart_param_t p0, p1;
  p1.d_long = ((sign & 1) << 31) | ((e & 0x7FF) << 20) | (M >> 3);
  param->d_ucs[0] = p0.d_ucs[0];
  param->d_ucs[1] = p0.d_ucs[1];
  param->d_ucs[2] = p0.d_ucs[2];
  param->d_ucs[3] = p0.d_ucs[3];
  param->d_ucs[4] = p1.d_ucs[0];
  param->d_ucs[5] = p1.d_ucs[1];
  param->d_ucs[6] = p1.d_ucs[2];
  param->d_ucs[7] = p1.d_ucs[3];
}

const unsigned char g_uart_send_head[] = {
  0xaa, 0x55
};

float getDistance() {
  digitalWrite(TrigPin,LOW);
  delayMicroseconds(2);
  digitalWrite(TrigPin,HIGH);
  delayMicroseconds(10);
  digitalWrite(TrigPin,LOW);
  duration = pulseIn(EchoPin,HIGH);
  distance = duration/58;
  delay(50);  
  return distance;
}

void _uart_bobao1() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao1;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao2() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao2;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao3() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao3;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao4() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao4;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao5() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao5;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao6() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao6;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao7() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao7;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao9() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao9;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bobao16() {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bobao16;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 3] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 5);
}

void _uart_bozhensgshu(int zhengshu) {
  uart_param_t param;
    int i = 0;
    unsigned char buff[UART_SEND_MAX] = {0};
    for (i = 0; i < UART_MSG_HEAD_LEN; i++) {
        buff[i + 0] = g_uart_send_head[i];
    }
    buff[2] = U_MSG_bozhensgshu;
    param.d_int = zhengshu;
    _int16_to_int32(&param);
    buff[3] = param.d_ucs[0];
    buff[4] = param.d_ucs[1];
    buff[5] = 0;
    buff[6] = 0;
    for (i = 0; i < UART_MSG_FOOT_LEN; i++) {
        buff[i + 7] = g_uart_send_foot[i];
    }
    _uart_send_impl(buff, 9);
}

void setup(){
   Serial.begin(9600); 
   mySerial.begin(9600);
   ReadValue = 0;
   distance = 0;
   yuyin = 0; 
   AnalogValue = 0;
   Value1 = 0;
   Temperature = 0;
   Humidity = 0;
   Soilhum = 0; 
   Waterlevel = 0;  
   Value2 = 0;
  
   Wire.begin(21,22); 
   lcd.init();
   lcd.backlight(); 
   lcd.display();
   lcd.clear();
  
   pinMode(SteamPin, INPUT);
   pinMode(BuzzerPin, OUTPUT); 
   pinMode(PhotoresistorPin, INPUT);
   pinMode(MotorPin1,OUTPUT); 
   pinMode(MotorPin2,OUTPUT);
   pinMode(LED_PIN, OUTPUT);
   pinMode(TrigPin,OUTPUT);
   pinMode(EchoPin,INPUT); 
   pinMode(SoilHumidityPin,INPUT);
   pinMode(WaterLevelPin,INPUT);
   pinMode(RelayPin,OUTPUT);
   myservo.attach(ServoPin);
   myservo.write(180);
   delay(1000);
   ledcAttachChannel(BuzzerPin, 1000, 8, 4);
}

void loop(){
   int chk = DHT11.read(DHT11PIN); 
   Temperature = DHT11.temperature;
   Humidity = DHT11.humidity;
   ReadValue = analogRead(PhotoresistorPin);
   AnalogValue = analogRead(SteamPin);
   Value1 = round((AnalogValue / 4096.0) * 100); 
   Soilhum = analogRead(32);
   Waterlevel = analogRead(33);
   Value2 = round((Soilhum / 4096.0) * 100); 
   distance = getDistance();
   lcd.setCursor(1, 0);
   lcd.print("Voice Controll");
   lcd.setCursor(3, 1);
   lcd.print("Smart Farm");
  
   if (mySerial.available() > 0) { 
     yuyin = mySerial.read();
     Serial.println(yuyin);
     if (yuyin == 1) {
       analogWrite(LED_PIN, LED_MEDIUM);
    }
     if (yuyin == 2) { 
       analogWrite(LED_PIN, LED_OFF);
    }
     if (yuyin == 3) {
       analogWrite(LED_PIN, LED_BRIGHT); 
    } 
     if (yuyin == 4) {
       analogWrite(LED_PIN, LED_DIM); 
    }
     if (yuyin == 5) { 
       analogWrite(MotorPin1, 100);
       analogWrite(MotorPin2, 0);
    }
     if (yuyin == 7) { 
       analogWrite(MotorPin1, 200);
       analogWrite(MotorPin2, 0);
    }
     if (yuyin == 8) {
       analogWrite(MotorPin1, 100);
       analogWrite(MotorPin2, 0);
    }
     if (yuyin == 6) {
       analogWrite(MotorPin1, 0);
       analogWrite(MotorPin2, 0);
    }
     if (yuyin == 11) {
       ledcWriteTone(BuzzerPin, 262);
       delay(200);
       ledcWriteTone(BuzzerPin, 294);
       delay(200);
       ledcWriteTone(BuzzerPin, 330);
       delay(200);
       ledcWriteTone(BuzzerPin, 349);
       delay(200);
       ledcWriteTone(BuzzerPin, 392);
       delay(200);
       ledcWriteTone(BuzzerPin, 440);
       delay(200);
       ledcWriteTone(BuzzerPin, 494);
       delay(200);
       ledcWriteTone(BuzzerPin, 0);
       delay(200);
    }
     if (yuyin == 12) { 
       ledcWriteTone(BuzzerPin, 0);
    }
     if (yuyin == 34) {
       myservo.write(80); 
       delay(1000); 
    }
     if (yuyin == 35) {
       myservo.write(180);
       delay(1000);
    }
     if (yuyin == 47) { 
        yuyin = 0;
        delay(2000);
        _uart_bobao1();
        delay(2000);
        _uart_bozhensgshu(Temperature);
        delay(2000);
        _uart_bobao2();
        delay(2000);
    }
     if (yuyin == 48) { 
        yuyin = 0;
        delay(2000);
        _uart_bobao4();
        delay(2000);
        _uart_bozhensgshu(Humidity);
        delay(2000);
    }
     if (yuyin == 50) {
       yuyin = 0;
       delay(3000);
       _uart_bobao5();
       delay(3000);
       _uart_bozhensgshu(ReadValue);
       delay(2000);
    }
     if (yuyin == 49) { 
       yuyin = 0;
       delay(3000);
       _uart_bobao3();
       delay(3000);
       _uart_bozhensgshu(Value1);
       delay(2000);
    }
     if (yuyin == 54) {
       yuyin = 0;
       delay(2000);
       _uart_bobao9();
       delay(2000);
       _uart_bozhensgshu(distance);
       delay(1000);
       _uart_bobao16();
       delay(2000);
    }
     if (yuyin == 51) {
       yuyin = 0;
       delay(3000);
       _uart_bobao6();
       delay(3000);
       _uart_bozhensgshu(Value2);
       delay(2000);
    }
     if (yuyin == 52) { 
       yuyin = 0;
       delay(2000);
       _uart_bobao7();
       delay(2000);
       _uart_bozhensgshu(Waterlevel);
       delay(2000);
     }
   } 
    if (Value2 <= 15 && Waterlevel >= 800) {
     ledcWriteTone(BuzzerPin, 494);
     delay(200);
     if (yuyin == 9) { 
       yuyin = 0;
       delay(1000);
       digitalWrite(RelayPin,HIGH); 
       delay(400); 
       digitalWrite(RelayPin,LOW);
       delay(700);
     }
   }
   ledcWriteTone(BuzzerPin, 0); 
}
```
#### 4.4.12.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and insert the soil humidity sensor into a potted plant and put water into the plastic box. The LCD1602 will display “Voice Control Smart Farm”.

![Img](../media/AWD11.jpg)

Say hello to the house to activate the Xiaozhi, and you can say command words such as “turn on the light” / “I’m back”, and it replies you lights on. Say “turn the light up”, and it replies lights turning up; Say “turn the light down”, and it replies lights turning down. Say words such as “turn off the light” / “I’m out”, and it replies you lights out.

Say words like “turn on the fan”, and it replies you and the fan starts to work. Say “speed up”, and the fan will rotate faster; Say “slow down”, the fan will rotate slower. When you say words like “turn off the fan”, it will also answer you with the fan stopping.

Say words like “play some music” or “stop the music”, and the buzzer will work in accordance with your instructions.

When you ask the smart farm to feed or not to feed, it will make a responce and the feed box will open or close.

Ask what the current temperature or/and humidity value is. It will broadcast the temperature value in Celsius and the humidity in percentage: “The temperature/humidity is being read” + “The current temperature/humidity is” + “*the detected value of the XHT11 sensor*”.

Ask what the current light intensity is, and the voice module will voice announce its analog value: “The light intensity is being read” + “The current light intensity is” + “*the detected analog value of the photoresistor*”.

Simialrly, when you ask the smart farm to tell you the current rain volume(percentage), the distance(cm), the soil humidity(percentage) and the water level(analog value), it will answer according to your question(s).

When the detected soil humidity value is lower than the set threshold, while the water level value is higher than its threshold, the buzzer alarms for a need of irrigation. At this time, you can order the smart farm to irrigate, and the water pump will work.