### 4.3.1 Light up LED

#### 4.3.1.1 Introduction

Here we guide you step by step to learn how to light up LED, covering basic circuit knowledge (working principle), components (such as resistors and power supplies) and practical operation (circuit design). Whether you are a beginner or an electronics enthusiast, you can easily light up an LED with these practical and easy-to-understand instructions.

#### 4.3.1.2 Component Knowledge

![Img](../media/led.png)

**LED:**

LEDs convert electric energy into light energy. It works based on the photoelectric effect of semiconductors. 

Specifically, the heart of the LED is a semiconductor chip, composed of P- and N-type semiconductors, between which P-N junctions are formed. When current is applied to this chip through the wire, electrons are injected into the P region from the N region, while holes are injected in the opposite direction(P to N), and these few carriers (electrons and holes) are combined near the P-N junction, and energy is released during combination, thus producing light.

LED chips of different materials emit different colors of light. For example, gallium nitride (GaN) semiconductors are often used in blue LEDs. By changing materials and packaging process, LEDs can emit different colors, including cool white, warm white and colorful.

LED is a solid-state semiconductor that converts electrical energy into visible light, so it is also called solid-state lighting.

**Various LED:**

![Img](../media/cou1.png)

**LED module** is a device to output, whose brightness and blinks can be set. For how to use, you only need to directly plug it into digital output pins on the development board.

![Img](../media/cou12.png)

**Working principle:** When S is at a high level, Q1 triode is into conduction, and VCC voltage passes through LED to light up it. 

![Img](../media/couy1.png)

**Parameters:**

- Operating voltage: DC 3.3V~5V
- Operating current: (Max)1.5mA@5V
- Max power: 0.0075W

#### 4.3.1.3 Wiring Diagram

- Connect the LED module to io27.

⚠️ **Attention: You do not need to disassemble the smart farm and re-connect the module. Here this disgram will be convenient for you to program and write code.**

![Img](../media/couj1.png)

#### 4.3.1.4 Test Code

All code files are saved in the `Arduino_codes` folder. Here we choose the folder `4_3_1_LED_Blinking` in it:

![Img](../media/couj0.png)

Open the code file `4_3_1_LED_Blinking.ino` in Arduino IDE.

```c++
const int LED_Pin = 27;

void setup() {
  pinMode(LED_Pin, OUTPUT);
}

void loop() {
  digitalWrite(LED_Pin, HIGH);
  delay(1000);
  digitalWrite(LED_Pin, LOW);
  delay(1000);
}
```

#### 4.3.1.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and you will see the LED blinks per second, because io27 on ESP32 board outputs high and low level alternatively every second.

![Img](../media/LED-blinking.gif)

Besides, various interactive applications can also be realized via an LED, like breathing LED, water flow lights and flashing police light.

| Power Level | Result  |
| :---------: | :-----: |
|    HIGH     | LED on  |
|     LOW     | LED off |

#### 4.3.1.6 Code Explanation

(1) Declare an `LED_Pin` and assign digital pin `IO27` to it.

```c
const int LED_Pin = 27; // Define LED GPIO pin
```
- `const int` → Declare an **integer** variable with a fixed value (unmodifiable when running)
- `LED_Pin` → variable name, **LED pin**
- `=` → Assignment operator, which assigns a value on the right to a variable on the left. Official definition: [=(assignment operator) | Arduino Documentation](https://docs.arduino.cc/language-reference/en/structure/arithmetic-operators/assignment/)

- `27` → set LED control pin to **GPIO27**

(2) `void setup(){}` : When the code starts running, the setup () function is called. It initializes variables, pin modes, libraries. It runs only once after each power on or reset of the board.

```c
void setup(){
    ...
}
```

- Official definition: [setup() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/structure/sketch/setup/)

(3) Set the working mode of the LED digital pin.

```c
// Set LED_Pin to output
  pinMode(LED_Pin, OUTPUT);
```

- `pinMode()` → Arduino specific function to set the pin mode
- `LED_Pin` → set pins (previously defined GPIO27)
- `OUTPUT` → Set to output mode (voltage control)

- Official definition: [pinMode() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/digital-io/pinMode/)

(4) `void loop(){}` : Equivalent to an endless loop while(1){}. Custom functions are called in `setup()` and `loop()`. Note that the setup and loop are required, otherwise an error will be reported.

```c
void loop(){
    ...
}
```

- Official definition: [loop() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/structure/sketch/loop/)

(5) Set the LED digital pin to a high level to light up the LED.

```c
digitalWrite(LED_Pin, HIGH); // Turn on the LED (HIGH).
```

- `digitalWrite()` → Arduino output digital signals
- `LED_Pin` → LED pin to be controlled
- `HIGH` → Output high level (usually 3.3V/5V)

- Official definition: [digitalWrite() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/digital-io/digitalwrite/)

(6) Delay

```c
delay(1000);   // Delay 1s.
```

- `delay()` → Arduino delay function
- `1000` → Milliseconds (1000ms=1s)
- The CPU idles while waiting

(7) Set the LED digital pin to low to prevent the LED from lighting up.

```c
digitalWrite(LED_Pin, LOW);   // Turn off the LED by lowering the voltage.
```

- `digitalWrite()` → Arduino digital output function
- `LED_Pin` → LED pin to be controlled (GPIO27)
- `LOW` → Output low (0V)
