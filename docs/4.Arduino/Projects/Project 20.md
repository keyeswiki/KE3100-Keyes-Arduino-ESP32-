### 4.4.6 Voice Control Fan

#### 4.4.6.1 Introduction

Summer has arrived, and fans have become the saviors at home or on the farm. But do you find it a bit troublesome to manually control the fan every time? Just imagine, all you need to do is say some words and the fan will obediently follow your instructions. How convenient that would be!

In this project, we build a voice control fan system with a voice module and a motor, so you can turn on/off and adjust its speed by some words.

![Img](../media/cout5.jpg)

#### 4.4.6.2 Wiring Diagram

- Connect the motor IN- to io18 and IN+ to io19.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj64.png)

------

#### 4.4.6.3 Code Flow

![Img](../media/flo5.png)

------

#### 4.4.6.4 Test Code

Open `4_4_6_Voice-Control-Fan-System.ino` in Arduino IDE.

```c++
#include <SoftwareSerial.h>

const int RX_PIN = 23; 
const int TX_PIN = 5;
const int MotorPin1 = 19;
const int MotorPin2 = 18; 

SoftwareSerial mySerial(RX_PIN, TX_PIN); 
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

void setup(){
  Serial.begin(9600); 
  mySerial.begin(9600);
  yuyin = 0;
  pinMode(MotorPin1,OUTPUT);
  pinMode(MotorPin2,OUTPUT);
}

void loop(){
  if (mySerial.available() > 0) { 
    yuyin = mySerial.read();
    Serial.println(yuyin); 
    if (yuyin == 5) { 
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 100);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 7) { 
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 200);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 8) { 
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 100);
      analogWrite(MotorPin2, 0);
    }
    if (yuyin == 6) { 
      yuyin = 0;
      delay(2000);
      analogWrite(MotorPin1, 0);
      analogWrite(MotorPin2, 0);
    }
  }
}
```

#### 4.4.6.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and say hello to the house to activate the Xiaozhi.

Say words like “turn on the fan”, and it replies you and the fan starts to work. Say “speed up”, and the fan will rotate faster; Say “slow down”, the fan will rotate slower. When you say words like “turn off the fan”, it will also answer you with the fan stopping.

![Img](../media/Voice-Control-Fan-System.gif)