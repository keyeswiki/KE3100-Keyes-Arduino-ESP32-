### 5.3.2 Change LED Brightness

#### 5.3.2.1 Introduction

Here we introduce you how to adjust the brightness of LED via Pulse Width Modulation(PWM). It changes the brightness by quickly switching the power supply. In detail, PWM controls the average current of the LED by adjusting the duty cycle of signals, thus achieving stepless adjustment of brightness.

This project cover s PWM principle, circuit design, programming and practical operation, aiming at controlling LED brightness and applying it to many other experiments.

#### 5.3.2.2 Knowledge

**Analog / Digital signal** 

An Analog Signal is a continuous signal in both time and value. On the contrary, a Digital Signal is a time series consisting of a sequence of quantities. Most signals in life are analog signals. A familiar example of an Analog Signal would be how the temperature throughout the day is continuously changing and could not suddenly change instantaneously from 0℃ to 10℃. However, Digital Signals can instantaneously change in value. This change is expressed in numbers as 1 and 0 (binary). Their differences can more easily be seen when compared when graphed as below. 

![Img](../media/j19.png)

**PWM**

PWM, Pulse Width Modulation, is a very effective method for using digital signals to control analog circuits. Common processors cannot directly output analog signals. PWM technology makes it very convenient to achieve this conversion (translation from digital to analog signals). 

PWM technology uses digital pins to send certain frequencies of square waves, that is, the output of high levels and low levels, which alternately last for a certain period. The total time is generally fixed, which is called the **period** (the reciprocal of the period is frequency). The time of high level outputs are generally called “pulse width”, and the duty cycle is the percentage of the ratio of pulse duration, or pulse width (PW) to the total period (T) of the waveform. The longer the high levels last, the longer the duty cycle and the higher the corresponding voltage in the analog signal will be. 

The following figures show how the analog signal voltages vary between 0V-5V (high level is 5V) corresponding to the pulse width 0%-100%.

![Img](../media/j20.png)

The longer the PWM duty cycle is, the higher the output power will be. So we can use PWM to control the brightness of an LED or the speed of DC motor. PWM is not real analog, but the effective value of the voltage is equivalent to the corresponding analog. Therefore, we can control the output power of output modules.

**ESP32** & **PWM**

There are 16 channels for LEDC(PWM) interfaces on ESP32, each of which can independently control frequency, duty cycle, and even accuracy. Unlike traditional PWM pins, ESP32’s are configurable, with one or more PWM output pins per channel. The relationship between maximum frequency and bit accuracy is shown in the following formula:

![Img](../media/j22.png)

The maximum number of bits is 31. For example, PWM with 8-bit precision(2^8 = 256. Value range: 0 ~ 255), so the maximum frequency is 80,000,000/255 = 312,500Hz.

#### 5.3.2.3 Wiring Diagram

- Connect the LED module to io27.

![Img](../media/couj1.png)

#### 5.3.2.4 Test Code

Open `5_3_2_Breathing_LED.sb3`.

**Code Blocks**

① **Variable**:

![Img](../media/Var-1.png)

This block declares global or local, and sets the type, name and assignment of the variable. **item** is the variable name.

![Img](../media/Var-2.png)

Variable item.

![Img](../media/Var-3.png)

This block will increase or decrease one on the value of the variable when it is execute each time.

![Img](../media/Var-4.png)

② **Control**: It can set the number of loop. “10” in it can be modified.

![Img](../media/b06.png)

③ **LED:** It sets the output PWM to the designated pin of the LED. Just set a corresponding pin, channel (a total of 16 channels, 0 ~15) and the analog value, and the PWM value can be output.

![Img](../media/b07.png)

![Img](../media/b08.png)![Img](../media/b09.png)

**Complete Code**

![Img](../media/KidsBlock-code2.png)

#### 5.3.2.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you will see the LED gradually lights up and then dims, repeatedly. 

![Img](../media/LED-Breathing.gif)

#### 5.3.2.6 Code Explanation

(1) The LED gradually lights on: item becomes from 0 to 255, with adding 1 each time.

![Img](../media/b10.png)


(2) The LED gradually dims out: item becomes from 255 to 0, with minus 1 each time.

![Img](../media/b11.png)