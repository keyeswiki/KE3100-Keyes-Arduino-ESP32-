### 4.4.2 Light Control System

#### 4.4.2.1 Introduction

In this project, we will construct a light control system by a photoresistor and an LED. It is an intelligent system to adjust light, which saves energy and enhance efficiency as well. 

![Img](../media/cout2.png)

This system is compatible with multiple conditions. Thanks to its photoresistor, it is able to detect the light intensity in day or at night, realizing a more intelligent and energy-saving system. 

When the photoresistor detects that ambient brightness is lower than the set value, LED lights up. On the contrary, if the ambient light intensity is higher than the set value, photorisistor will send a different signal to turn off the LED. You can also ask what the current light intensity is, and the voice module will voice announce its analog value.

#### 4.4.2.2 Wiring Diagram

- Connect the LED to io27.

- Connect the photoresistor to io34.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj22.png)

#### 4.4.2.3 Code Flow

![Img](../media/flo2.png)

#### 4.4.2.4 Test Code

Open `4_4_2_Light-Control-System.ino` in Arduino IDE.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

```c++
#include <SoftwareSerial.h>
#include <Wire.h>

const int PhotoresistorPin = 34; 
const int LED = 27;  
const int RX_PIN = 23; 
const int TX_PIN = 5;

SoftwareSerial mySerial(RX_PIN, TX_PIN); 

volatile int yuyin;
volatile int ReadValue;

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
   yuyin = 0;  
   Wire.begin(21,22);
   pinMode(PhotoresistorPin, INPUT);
   pinMode(LED, OUTPUT);
}

void loop(){
   ReadValue = analogRead(PhotoresistorPin);
   delay(100);
   if (mySerial.available() > 0) { 
     yuyin = mySerial.read();
     Serial.println(yuyin); 
     if (yuyin == 50) { 
       yuyin = 0;
       delay(3000);
       _uart_bobao5();
       delay(3000);
       _uart_bozhensgshu(ReadValue);
       delay(2000);
     }
   }  
   if (ReadValue >= 800) { 
     digitalWrite(LED,LOW);
   } else { 
     digitalWrite(LED,HIGH);
  }
}
```

#### 4.4.2.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and when the value of the photoresistor is greater than 800 (in daytime), LED goes off. However, if the value is less than 800, LED will automatically light on. 

Say hello to the house to activate the Xiaozhi, and you can ask what the current light intensity is, and the voice module will voice announce its analog value: “The light intensity is being read” + “The current light intensity is” + “*the detected analog value of the photoresistor*”.

![Img](../media/Light-Control-System.gif)

**Various conditions adopt this type of system. Thanks to its photoresistor, it is able to detect the light intensity in day or at night, which saves energy and intellectualize the whole system. **