### 4.3.13 I2C LCD1602 Module

#### 4.3.13.1 Introduction

Here we introduce you an I2C 1602 LCD that adopts the PCF8574T driver chip and can emit white light (blue background). This project covers its working principle, pin functions, circuit design and how to show contents by microcontroller(like ESP32). So you can program to show strings and numbers.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply it for vivid and clear visual effect.

#### 4.3.13.2 Component Knowledge

![Img](../media/lcd.png)

This I2C  LCD 1602 display is able to show a maximum of 16 x 2 letters. Except letters, it also displays numbers, symbols and even ASCII codes. Here is a one-color LCD 1602 display (7 I/O ports of the control board are required for operation) and its pins: 

![Img](../media/lcd-1.png)

It integrates I2C interface, serial input and parallel output, which allows us to operate LCD1602 by only 4 wires.

![Img](../media/lcd-2.png)

The IC chip used in this module is PCF8574T (PCF8574AT), and its default I2C address is 0x27(0x3F).

There is a metal potentiometer on the back. You can adjust the contrast by the potentiometer with a screwdriver.

![Img](../media/lcd-3.png)

When you rotate the potentiometer, the screen will become lighter or darker to make the font clearer.

**Schematic diagram:**

![Img](../media/lcd-5.png)

**Parameters:**

- Display pixel: 16 * 2 characters
- Chip operating voltage: 4.5 ~ 5.5V
- Operating current: 2.0mA (5.0V)
- Best operating voltage: 5.0V
- I2C address: 0x27
- Back-light (blue background and white back-light)
- The wiring pins on the back: GND, VCC, SDA(data line), SCL(clock line); SDA and SCL are for IIC communication.

**I2C address:**

The default address is usually 0x27. Sometimes it is 0x3F. If it is 0x27, you can modify it by short-circuiting the A0/A1/A2 pads; By default, A0/A1/A2 is 1. If the pad is short-circuited, A0/A1/A2 is 0.

![Img](../media/lcd-6.png)

**Contrast:**

This potentiometer is used to adjust the contrast. Rotate it clockwise to show the text on it clearer.

![Img](../media/lcd-7.png)

**I2C Serial Communication:**

I2C communication, known fully as Inter-Integrated Circuit (IIC) or Two-Wire Interface (TWI), is a commonly-used dual-bus(a host and a slave) communication protocol, which is developed by Phillips Semiconductor (purchased by US NXP Semiconductors).

The biggest advantage is that only two wires complete the transmission of data, which largely simplifies circuits. In total, I2C bus can connect 127 nodes in parallel, so it supports multiple hosts and slaves. 

Generally, external power supply is needless for slaves, as I2C bus will transmit the power to them:

![Img](../media/cou75.png)

I2C bus transmits data via 8-bit data transmission. Usually, one-byte-data is composed of nine clock signals, eight of which transmit data and the last one marks the end of transmission. Moreover, I2C bus supports multi-byte data transmission by repeating the above process continuously.

I2C Protocol basically consists of:

- Starting signal: Before transmission, sender transmits a starting signal to inform receiver of starting point.
- Address: It notifies receiver to whom the data is being sent. 
- Data: It is transmitted one byte each time and bit by bit. 
- Ending Signal: When finishing transmission, sender ends data with an ending signal to inform receiver that process is over. 

We provide you with a library file **Wire.h** on Arduino for I2C protocol, in which functions can be directly called to communicate with I2C/TWI devices.

For details of library, please refer to https://www.arduino.cc/reference/en/language/functions/communication/wire/

#### 4.3.13.3 Wiring Diagram

- Connect the I2C LCD1602 to BUS I2C: SDA to (SDA:IO21); SCL to (SCL:IO22).

![Img](../media/couj72.png)

#### 4.3.13.4 Test Code

⚠️ **Import the library `LiquidCrystal_I2C.zip` first**.

Open `4_3_13_LCD1602.ino` in Arduino IDE.

```c++
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

void setup() {
  lcd.init();
  lcd.backlight();
  //lcd.noBacklight();

  lcd.setCursor(0, 0);
  lcd.print("HELLO WORLD 0");
  lcd.setCursor(0, 1);
  lcd.print("HELLO WORLD 1");

  // lcd.clear();
}

void loop() {
}
```
#### 4.3.13.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and you can see the I2C LCD1602 module shows “**HELLO WORLD 0**” and “**HELLO WORLD 1**”.

![Img](../media/cou78.png)

After wiring up and uploading the code, if you cannot see anything on the module, please rotate the potentiometer to adjust the contrast.

#### 4.3.13.6 Code Explanation

(1) Include library to drive LCD 1602.

```c++                  
#include <LiquidCrystal_I2C.h>
```
- Create `LiquidCrystal_I2C` class to connect the board to the specific LCD 1602.

   - LiquidCrystal_I2C(uint8_t lcd_Addr,uint8_t lcd_cols,uint8_t lcd_rows)

     - `lcd_Addr`：LCD 1602 default address 0x27

     -  `lcd_cols`：LCD 1602’s 16 columns

     -  `lcd_rows`：LCD 1602’s 2 rows

(2) Initialize LCD 1602

```c++
lcd.init()
```

(3) Turn on back light.

```c++
lcd.backlight()
```

(4) Turn off back light.

```c++
lcd.noBacklight()
```

(5) Turn on LCD 1602.

```c++
lcd.display()
```

(6) Fast turn off LCD 1602.

```c++
lcd.nodisplay()
```

(7) Clear the display

```c++
lcd.clear()
```

(8) Set the curser to (X, X).

```c++
lcd.setCursor(uint8_t col,uint8_t row)
```

(9) Print texts on LCD 1602.

```c++
lcd.print(data,BASE)
```
- `data`: char, byte, int, long, string

- `BASE` (Optional): The base number of the printed number.
- `BIN`: For binary (with base 2)
  
- `DEC`: For decimal (with base 10)
  
- `OCT`: For octal (with base 8)
  
- `HEX`: For hexadecimal (with base 16)
