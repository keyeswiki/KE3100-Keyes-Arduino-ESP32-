### 5.3.9 Photoresistor

#### 5.3.9.1 Introduction

Here we introduce you a photoresistor, an electronic component that detects ambient light intensity and is often used in automatic lighting control, light intensity monitoring and energy saving systems. This project covers its working principle, types(photoresistor or photodiode), circuit design and how to read light intensity analog by microcontroller(like ESP32). So you can program to obtain light intensity values, so as to automatically turn on/off light and adjust brightness. 

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the photoresistor to provide your projects with light sensing function.

#### 5.3.9.2 Component Knowledge

![Img](../media/cou2.png)

Based on photoconductivity effect, a **photoresistor** is a kind of resistor made of  semiconductor materials such as cadmium sulfide or cadmium selenide, whose resistance changes with the ambient light intensity.

**Schematic diagram:**

![Img](../media/couy21.png)

When there is no light exposure, the resistance is approximately 0.5 MΩ, and the voltage detected at the signal pin 2 is close to 0. When light hits the photoresistor, the stronger the light is, the smaller the resistance will be, the greater the VCC voltage will pass through the photoresistor, so the greater the voltage at S will be.

**Parameters:**

- Operating voltage: DC 3.3V~5V
- Operating current: (Max)0.2mA@5V
- Maximum power: 0.001W
- Spectral peak: 540nm
- Bright resistance (10lux): 5~10KΩ
- Dark resistance: 0.5MΩ

#### 5.3.9.3 Wiring Diagram

- Connect the photoresistor to io34.

![Img](../media/couj21.png)

#### 5.3.9.4 Test Code

Open `5_3_9_Photoresistor.sb3`.

**Light Block**

Read the light intensity value (analog) of the photoresistor.

![Img](../media/b32.png)

**Complete Code**

![Img](../media/KidsBlock-code12.png)

#### 5.3.9.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the monitor prints the analog values of the photoresistor. The brighter the light is, the greater the value will be.

![Img](../media/Photor-1.jpg)

**Serial monitor prints:**

![Img](../media/photordata1.png)

#### 5.3.9.6 Code Explanation

(1) Set the serial baud rate and the pin of the sensor to input mode.

![Img](../media/b33.png)

(2) The monitor prints the analog values of the photoresistor.

![Img](../media/b34.png)