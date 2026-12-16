### 5.3.1 Light up LED

#### 5.3.1.1 Introduction

Here we guide you step by step to learn how to light up LED, covering basic circuit knowledge (working principle), components (such as resistors and power supplies) and practical operation (circuit design). Whether you are a beginner or an electronics enthusiast, you can easily light up an LED with these practical and easy-to-understand instructions.

#### 5.3.1.2 Component Knowledge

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

- **Parameters:**
	- Operating voltage: DC 3.3V~5V
	- Operating current: (Max)1.5mA@5V
	- Max power: 0.0075W


#### 5.3.1.3 Wiring Diagram

- Connect the LED module to io27.

⚠️ **Attention: You do not need to disassemble the smart farm and re-connect the module. Here this disgram will be convenient for you to program and write code.**

![Img](../media/couj1.png)

#### 5.3.1.4 Test Code

All code files are saved in the `KidsBlock(Scratch)_codes` folder. 

Click “**file**” to choose “**Load from your computer**”, open the code file `5_3_1_LED_Blinking.sb3`.

![Img](../media/couj-01-1.png)

![Img](../media/Equip-13.png)

**Code Blocks**

① **Events**: The start of the execution of a code.

![Img](../media/Start.png)

② **Control**: Code run in here and are executing all the time (in a loop).

![Img](../media/b0.png)

③ **LED**: This block controls the ON/OFF of an LED. You only need to set the pin and power level(HIGH/LOW).

![Img](../media/b01.png)

④ **Control**: The delay seconds can be modified as needed. 

![Img](../media/b00.png)

**Complete Code**

![Img](../media/KidsBlock-code1.png)

#### 5.3.1.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you will see the LED blinks per second, because io27 on ESP32 board outputs high and low level alternatively every second.

![Img](../media/LED-blinking.gif)

Besides, various interactive applications can also be realized via an LED, like breathing LED, water flow lights and flashing police light.

| Power Level | Result  |
| :---------: | :-----: |
|    HIGH     | LED on  |
|     LOW     | LED off |

#### 5.3.1.6 Code Explanation

(1) Set `LED` pin to digital `IO27` and the output to HIGH.

![Img](../media/b02.png)

(2) Add a delay of 1s.

![Img](../media/b00.png)

(3) Set `LED` pin to digital `IO27` and the output to LOW, and also add a delay of 1s.

![Img](../media/b04.png)

(4) Set the LED blink all the time.

![Img](../media/b05.png)