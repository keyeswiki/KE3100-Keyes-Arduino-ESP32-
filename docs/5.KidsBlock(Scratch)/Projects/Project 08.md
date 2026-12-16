### 5.3.8 XHT11 Temperature and Humidity Sensor

#### 5.3.8.1 Introduction

Here we introduce you an XHT11 temperature and humidity sensor (compatible with DHT11), an electronic device used to measure the moisture content of soil, which is widely used in agriculture and environment monitoring. This project covers its working principle, pin functions, circuit design and how to read and process temperature and humidity by microcontroller(like ESP32). So you can program to monitor them in real-time.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to manage temperature and humidity intelligently.

#### 5.3.8.2 Component Knowledge

XHT11 temperature and humidity sensor outputs digital signals. It applies principles of analog signal acquisition and conversion as well as temperature and humidity sensing technology, so that it features long-term stability and high reliability. Besides, the sensor integrates a high-precision resistive humidity sensor and a resistive thermosensitive temperature sensor, and is connected with an 8-bit high-performance MCU.

![Img](../media/cou71.png)

**XHT11 Communication Means:**

XHT11 communicates through monobus(a single bus) which exchanges and controls data.

- Monobus transmits **Data Bit**:

	- Data format of monobus: transmit 40bit data every time, and high-bit first. 
	- 8bit humidity integer value + 8bit humidity decimal value + 8bit temperature integer value + 8bit temperature decimal value + 8bit parity.
	- **NOTE: Humidity decimal value equals 0.**

- **Parity Bit**:
	- 8bit humidity integer value + 8bit humidity decimal value + 8bit temperature integer value + 8bit temperature decimal value. 
	- 8bit parity equals the end 8 bits of the result.


![Img](../media/cou73-1.png)

**Timing diagram:** 

The host always reads the temperature and humidity values of last measurement from XHT11. Therefore, If the interval between two measurements is long, please consecutively detect twice and adopt the second result.

![Img](../media/cou73.png)

**Schematic diagram:**

![Img](../media/b31.png)

**Parameter:**

- Operating voltage: DC 3.3V~5V
- Operating current: (Max)2.5mA@5V
- Maximum power: 0.0125W
- Temperature range: -25 ~ +60°C (± 2℃)
- Humidity range: 5 to 95%RH (accuracy of ±5%RH at around 25 ° C)
- Output signal: Digital bidirectional single bus

#### 5.3.8.3 Wiring Diagram

- Connect the temperature and humidity sensor to io17.

![Img](../media/couj71.png)

#### 5.3.8.4 Test Code

Open `5_3_8_Read_XHT11.sb3`.

**DHT11 Blocks**

![Img](../media/dht11.png)

Initialize the pins and models of temperature and humidity (dht11, dht21, dht22).

![Img](../media/dht11-1.png)

Read the temperature value.

![Img](../media/dht11-2.png)

Read the humidity value.

![Img](../media/dht11-3.png)

**Complete Code**

![Img](../media/KidsBlock-code11.png)

#### 5.3.8.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and click ![Sarial2](../media/Sarial2.png) to set the baud rate to `9600`. You can see the serial monitor prints the temperature and humidity values detected by the XHT11 sensor.

![Img](../media/XHT11-photo.jpg)

**Serial monitor outputs:**

![Img](../media/dht11data.png)