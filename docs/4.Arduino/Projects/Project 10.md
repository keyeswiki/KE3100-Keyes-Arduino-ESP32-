### 4.3.10 Steam Sensor

#### 4.3.10.1 Introduction

Here we introduce you a steam sensor, a kind of liquid detector that is widely used in rain monitoring. This project covers its working principle, pin functions, circuit design and how to read and process water level data by microcontroller(like ESP32). So you can program to monitor rain water in real-time.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to detect rain accurately.

#### 4.3.10.2 Component Knowledge

The steam sensor detects the presence of water, so it is usually used in rain detection. If the rain hits the conductive pads on the sensor, it will send a signal to the main control board.

![Img](../media/cou41.png)

**Schematic diagram:**

![Img](../media/couy41.png)

The sensor detects the amount of water by the exposed printed parallel lines on the circuit board. The more water there is, the more wires will be connected. As the conductive contact area increases, the voltage output at pin 2 will gradually rise, so the analog value detected at the signal S will be larger. In addition to detecting the volume of water, it can also detect water vapor in the air.

**Parameter:**

- Operating voltage: DC 3.3V~5V
- Operating current: (Max) 1.5mA@5V
- Maximum power: 0.075W
- Signal type: Analog signal

#### 4.3.10.3 Wiring Diagram

- Connect the steam sensor to io35.

![Img](../media/couj41.png)

#### 4.3.10.4 Test Code

Open `4_3_10_Steam-Sensor.ino` in Arduino IDE.

```c++
const int SteamPin = 35;  

void setup() {
  Serial.begin(9600); 
  pinMode(SteamPin,INPUT);
}

void loop() {
  int ReadValue = analogRead(SteamPin);
  Serial.print("Steam Value: ");
  Serial.println(ReadValue);
  delay(500);
}
```

#### 4.3.10.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the currently detected values. The larger the wet area is on the module, the greater the value will be.

![Img](../media/Steam-1.jpg)

**Serial monitor outputs:** (baud rate: 9600)

![Img](../media/Steamdata.png)