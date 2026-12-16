### 4.3.9 Photoresistor

#### 4.3.9.1 Introduction

Here we introduce you a photoresistor, an electronic component that detects ambient light intensity and is often used in automatic lighting control, light intensity monitoring and energy saving systems. This project covers its working principle, types(photoresistor or photodiode), circuit design and how to read light intensity analog by microcontroller(like ESP32). So you can program to obtain light intensity values, so as to automatically turn on/off light and adjust brightness. 

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the photoresistor to provide your projects with light sensing function.

#### 4.3.9.2 Component Knowledge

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

#### 4.3.9.3 Wiring Diagram

- Connect the photoresistor to io34.

![Img](../media/couj21.png)

#### 4.3.9.4 Test Code

Open `4_3_9_Photoresistor.ino` in Arduino IDE.

```c++
const int Photoresistor_Pin = 34;

void setup() {
  Serial.begin(9600);
  pinMode(Photoresistor_Pin,INPUT);
}

void loop() {
  int ReadValue = analogRead(Photoresistor_Pin);
  Serial.print("Photoresistor value: ");
  Serial.println(ReadValue);
  delay(500);
}
```

#### 4.3.9.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the monitor prints the analog values of the photoresistor. The brighter the light is, the greater the value will be.

![Img](../media/Photor-1.jpg)

**Serial monitor prints:** (baud rate: 9600)

![Img](../media/Photordata.png)

More code explanations: [https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/](https://docs.arduino.cc/language-reference/en/functions/analog-io/analogRead/) 