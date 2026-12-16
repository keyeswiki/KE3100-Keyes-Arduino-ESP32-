#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int RX_PIN = 23; 
const int TX_PIN = 5; 
const int SteamPin = 35; 
const int BuzzerPin = 16;

SoftwareSerial mySerial(RX_PIN, TX_PIN); 

LiquidCrystal_I2C lcd(0x27, 16, 2); 

volatile int yuyin;
volatile double AnalogValue;
volatile int Value;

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
   mySerial.begin(9600); 
   Serial.begin(9600);
   yuyin = 0; 
   AnalogValue = 0; 
   Value = 0;
   Wire.begin(21,22);
   lcd.init(); 
   lcd.backlight();
   lcd.display();
   lcd.clear(); 
   pinMode(SteamPin, INPUT); 
   pinMode(BuzzerPin, OUTPUT);
}

void loop(){
   AnalogValue = analogRead(SteamPin);
   Value = round((AnalogValue / 4096.0) * 100); 
 
   lcd.setCursor(0, 0);
   lcd.print(String("RainWater(%):") + String(Value));
   lcd.setCursor(0, 1);
   lcd.print("");
   if (mySerial.available() > 0) {
     yuyin = mySerial.read(); 
     Serial.println(yuyin);
     if (yuyin == 49) { 
       yuyin = 0;
       delay(3000);
       _uart_bobao3();
       delay(3000);
       _uart_bozhensgshu(Value);
       delay(2000);
     }
   }
   if (Value >= 10 && Value < 40) { 
     for (int i = 0; i < 3; i++) {
       tone(BuzzerPin,200); 
       delay(100);
       noTone(BuzzerPin);
       delay(100);
     } 
   } else if (Value >= 40 && Value <= 90) { 
     for (int i = 0; i < 3; i++) {
       tone(BuzzerPin,400); 
       delay(100);
       noTone(BuzzerPin);
       delay(100);
     }
   } else if (Value > 90) { 
     for (int i = 0; i < 3; i++) {
       tone(BuzzerPin,600);
       delay(100);
       noTone(BuzzerPin);
       delay(100);
     }
   }
   noTone(BuzzerPin);
   delay(500);
   lcd.clear(); 
}