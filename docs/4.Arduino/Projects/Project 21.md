### 4.4.7 Smart Feeding System

#### 4.4.7.1 Introduction

In this project, the ultrasonic module detects whether animals are in the feeding area, and the Servo automatically opens the feed box for fowls. Besides, IOT enables remote monitoring of such feeding systems which provides much convenience. 

![Img](../media/cout6.png)

We also add a voice module to broadcast the distance value between the livestock and the feed box. Overall, the automation and remote operation are optimizing the feeding for this system.

#### 4.4.7.2 Wiring Diagram

- Connect the servo to io26.

- Connect the Echo of ultrasonic module to io13 and Trig to io14.

- Connect the TXD pin of the voice module to io5, RXD to io23.

![Img](../media/couj63.png)

#### 4.4.7.3 Code Flow

![Img](../media/flo6.png)

#### 4.4.7.4 Test Code

Open `4_4_7_Intelligent-Feeding-System.ino` in Arduino IDE.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

```c++
#include <SoftwareSerial.h>
#include <ESP32Servo.h>  
Servo myservo; 

const int RX_PIN = 23;
const int TX_PIN = 5;
const int TrigPin = 14;
const int EchoPin = 13;
const int ServoPin = 26;

SoftwareSerial mySerial(RX_PIN, TX_PIN);

volatile int yuyin;
volatile int distance;
volatile int duration;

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

void setup(){
   Serial.begin(9600);
   mySerial.begin(9600);
   distance = 0; 
   yuyin = 0; 
   pinMode(TrigPin,OUTPUT);
   pinMode(EchoPin,INPUT); 
   myservo.attach(ServoPin);
   myservo.write(180);
   delay(1000);
}

void loop(){
   distance = getDistance();
   if (mySerial.available() > 0) {
     yuyin = mySerial.read();
     Serial.println(yuyin);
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
   }
   if (distance >= 2 && distance <= 7) { 
     myservo.write(80);
     delay(1000);
   } else { 
     myservo.write(180);
     delay(1000);
  }
}
```

#### 4.4.7.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and the feed box will open when the detected distance within 2cm to 7cm.

Say hello to the house to activate the Xiaozhi, and you can ask what is the distance now, and the voice module will reveal the value: “The distance is being read” + “The current distance is” + “*the detected distance value*” + “cm”.

![Img](../media/Intelligent-Feeding-System.gif)

⚠️ **ATTENTION**

Do not put your fingers into the box to avoid nipping! Do not block the door with something to avoid damaging servo!