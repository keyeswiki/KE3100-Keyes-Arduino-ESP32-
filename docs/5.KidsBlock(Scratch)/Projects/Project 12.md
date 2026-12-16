### 5.3.12 Water Level Sensor

#### 5.3.12.1 Introduction

Here we introduce you a water level sensor, a kind of liquid depth detector that is widely used in water tower monitoring, tank management and environment monitoring. This project covers its working principle, pin functions, circuit design and how to read and process water level data by microcontroller(like ESP32). So you can program to monitor water level in real-time, alarm when over-lined as well as perform data calibration and error correction.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to manage water level accurately.

#### 5.3.12.2 Component Knowledge

Same as the soil humidity sensor, this water level sensor works according to changes in the electrical conductivity. The less detection area the water covers, the lower electrical conductivity and the sensor analog value will be. It is simple and practical, suitable for agricultural irrigation and horticulture.

![Img](../media/Water-level.png)

**Schematic diagram:**

![Img](../media/Water-level1.png)

⚠️ Please note that the sensor is non-waterproof, except the detection area.

#### 4.3.12.3 Wiring Diagram

- Connect the water level sensor to io33.

![Img](../media/couj91.png)

#### 5.3.12.4 Test Code

Open `5_3_12_Water-Level-Sensor.sb3`.

**Water Level Block**

Read the water level height value (analog value) of the water level sensor.

![Img](../media/b37.png)

**Complete Code**

![Img](../media/KidsBlock-code15.png)

#### 5.3.12.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. Pour water into the box, and you can see the currently detected value will be printed on the monitor. Note that please do not wet other areas of the module.

![Img](../media/Water-1.jpg)

**Serial monitor outputs:**

![Img](../media/waterdata.png)