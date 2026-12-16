### 4.3.12 Water Level Sensor

#### 4.3.12.1 Introduction

Here we introduce you a water level sensor, a kind of liquid depth detector that is widely used in water tower monitoring, tank management and environment monitoring. This project covers its working principle, pin functions, circuit design and how to read and process water level data by microcontroller(like ESP32). So you can program to monitor water level in real-time, alarm when over-lined as well as perform data calibration and error correction.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to manage water level accurately.

#### 4.3.12.2 Component Knowledge

Same as the soil humidity sensor, this water level sensor works according to changes in the electrical conductivity. The less detection area the water covers, the lower electrical conductivity and the sensor analog value will be. It is simple and practical, suitable for agricultural irrigation and horticulture.

![Img](../media/Water-Level.png)

**Schematic diagram:**

![Img](../media/Water-Level1.png)

⚠️ Please note that the sensor is non-waterproof, except the detection area.

#### 4.3.12.3 Wiring Diagram

- Connect the water level sensor to io33.

![Img](../media/couj91.png)

#### 4.3.12.4 Test Code

Open `4_3_12_Water-Level-Sensor.ino` in Arduino IDE.

```c++
const int WaterLevelPin = 33; 

void setup() {

  Serial.begin(9600); 
  pinMode(WaterLevelPin,INPUT);
}

void loop() {

  int ReadValue = analogRead(WaterLevelPin);
  Serial.print("WaterLevel Value: ");
  Serial.println(ReadValue);
  delay(500);
}
```

#### 4.3.12.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. Pour water into the box, and you can see the currently detected value will be printed on the monitor. Note that please do not wet other areas of the module.

![Img](../media/Water-1.jpg)

**Serial monitor outputs: **(baud rate: 9600)

![Img](../media/Waterdata.png)