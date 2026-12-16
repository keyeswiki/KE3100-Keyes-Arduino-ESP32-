### 5.3.11 Soil Humidity Sensor

#### 5.3.11.1 Introduction

Here we introduce you a soil humidity sensor, an electronic device used to measure the moisture content of soil, which is widely used in agricultural irrigation, gardening and environment monitoring. This project covers its working principle, pin functions, circuit design and how to read and process humidity data by microcontroller(like ESP32). So you can program to monitor humidity in real-time, automatically control irrigation as well as perform data calibration and error correction.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to manage soil humidity intelligently.

#### 5.3.11.2 Component Knowledge

The sensor measures humidity by detecting changes in the electrical conductivity of the soil. When the soil is short of water, the electrical conductivity decreases and the sensor analog value decreases. On the contrary, if the soil is wet, the analog value increases. It is simple and practical, suitable for agricultural irrigation and horticulture.


![Img](../media/Soil-moisture.png)

**Schematic diagram:**

![Img](../media/couy81.png)

**Parameters:**

- Operating voltage: DC 3.3V~5V
- Signal type: Analog signal

#### 5.3.11.3 Wiring Diagram

- Connect the soil humidity sensor to io32.

![Img](../media/couj81.png)

#### 5.3.11.4 Test Code

Open `5_3_11_Soil-Humidity-Sensor.sb3`.

**Soil Moisture Block**

Read the soil moisture value (anaog value) from the soil humidity sensor.

![Img](../media/b36.png)

**Complete Code**

![Img](../media/KidsBlock-code14.png)

#### 5.3.11.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. Insert it into the soil or touch the detection area of the sensor with a wet finger and the currently detected humidity value will be printed on the monitor.  

![Img](../media/Soil-1.jpg)

**Serial monitor outputs:**

![Img](../media/soildata1.png)