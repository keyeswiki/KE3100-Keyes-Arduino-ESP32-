### 4.4.11 Auto-Irrigation System

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit to disturb normal operations but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

#### 4.4.11.1 Introduction

In this project, we stimulate irrigation via a water pump controlled by a relay module. Besides, we also determine whether there is water in the pool through water level sensor, and detect the soil humidity by soil humidity sensor. In this way, the system will be more intelligent in controlling the water pump. You can also ask the values and the voice module will answer you.

![Img](../media/cout10.png)

In this experiment, we implement a smart irrigation system by a soil humidity sensor, a water level sensor, a relay module and a water pump. We connect the two sensors on ESP32 development board and program to read their output values to control the relay and water pump. 

If the soil is very dry, the relay will turn on to control the water pump to irrigate plants; And if the water level is too low, the water pump will not be able to work, and the buzzer will alarm. In this way, plant watering and water level controlling are automatized, which raises production efficiency and reduces the time and efforts of manual operations.

#### 4.4.11.2 Wiring Diagram

- Connect the soil humidity sensor to io32.
- Connect the water level sensor to io33.
- Connect the passive buzzer to io16.
- Connect the TXD pin of the voice module to io5, RXD to io23.
- Connect the LCD1602 to BUS I2C: SDAto (SDA:IO21); SCLto (SCL:IO22).
- Connect the S pin of the relay to io25, NO to the ESP32 board’s 3V3 pin.
- Connect the red line of the water pump to the relay COM, the black line to the ESP32 board’s GND pin.

![Img](../media/couj102.png)

#### 4.4.11.3 Code Flow

![Img](../media/flo10.png)

#### 4.4.11.4 Test Code

Open `4_4_11_Auto-Irrigation.ino` in Arduino IDE.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

```c++
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int BuzzerPin = 16; 
const int SoilHumidityPin = 32; 
const int WaterLevelPin = 33; 
const int RelayPin = 25; 
const int RX_PIN = 23; 
const int TX_PIN = 5; 

LiquidCrystal_I2C lcd(0x27,16,2); 
SoftwareSerial mySerial(RX_PIN, TX_PIN); 

volatile double Soilhum;
volatile int Waterlevel;
volatile int Value;
volatile int yuyin;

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

void setup(){
   Serial.begin(9600);
   mySerial.begin(9600); 
  
   Soilhum = 0; 
   Waterlevel = 0; 
   Value = 0;
   yuyin = 0; 
   Wire.begin(21,22); 
   lcd.init();  
   lcd.backlight(); 
   lcd.display(); 
   lcd.clear();
  
   pinMode(BuzzerPin,OUTPUT);
   pinMode(SoilHumidityPin,INPUT);
   pinMode(WaterLevelPin,INPUT);
   pinMode(RelayPin,OUTPUT);
}

void loop(){
   Soilhum = analogRead(32); 
   Waterlevel = analogRead(33); 
   Value = round((Soilhum / 4096.0) * 100); 
   lcd.setCursor(0, 0);
   lcd.print(String("SoilHum(%):") + String(Value));
   lcd.setCursor(0, 1);
   lcd.print(String("WaterLevel:") + String(Waterlevel));
  
   if (mySerial.available() > 0) {
     yuyin = mySerial.read(); 
     Serial.println(yuyin); 
     if (yuyin == 51) { 
       yuyin = 0;
       delay(3000);
       _uart_bobao6();
       delay(3000);
       _uart_bozhensgshu(Value);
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
   if (Value <= 15) { 
     tone(BuzzerPin,659);
     delay(100);
     tone(BuzzerPin,880);
     delay(100);
     tone(BuzzerPin,988);
     delay(100);
     noTone(BuzzerPin); 
   }
   if (Waterlevel <= 600) { 
     tone(BuzzerPin,147);
     delay(100);
     tone(BuzzerPin,175);
     delay(100);
     tone(BuzzerPin,220);
     delay(100);
     noTone(BuzzerPin); 
   }
   if (Value <= 15 && Waterlevel >= 800) {
     digitalWrite(RelayPin,HIGH);
     delay(400);
     digitalWrite(RelayPin,LOW);
     delay(700);
   }
   delay(500);
   lcd.clear(); 
}
```

#### 4.4.11.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, insert the soil humidity sensor into a potted plant and put water into the plastic box. The LCD1602 will display the detected values in real time. 

Say hello to the house to activate the Xiaozhi, and you can ask it to tell you the values. It will broadcast these values.

When the value detected by the soil humidity sensor is lower than the set threshold, the buzzer emits alarm 1, indicating that the soil is too dry.

When the detected water level value is lower than the set threshold, the buzzer emits alarm 2, indicating that the water needs to be added in the box.

When the detected soil humidity value is lower than the set threshold, while the water level value is higher than its threshold, it pumps water for irrigation.

![Img](../media/Auto-Irrigation.gif)

**To sum up, we have achieved an analog auto-irrigation system in this project, which intelligently controls the on and off of the water pump according to the water level. In application, this system usually goes for household and agricultural production.**