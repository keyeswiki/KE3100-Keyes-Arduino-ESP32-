### 4.3.8 XHT11 Temperature and Humidity Sensor

#### 4.3.8.1 Introduction

Here we introduce you an XHT11 temperature and humidity sensor, an electronic device used to measure the moisture content of soil, which is widely used in agriculture and environment monitoring. This project covers its working principle, pin functions, circuit design and how to read and process temperature and humidity by microcontroller(like ESP32). So you can program to monitor them in real-time.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the sensor to manage temperature and humidity intelligently.

#### 4.3.8.2 Component Knowledge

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

![Img](../media/cou73-2.png)

**Parameter:**

- Operating voltage: DC 3.3V~5V
- Operating current: (Max)2.5mA@5V
- Maximum power: 0.0125W
- Temperature range: -25 ~ +60°C (± 2℃)
- Humidity range: 5 to 95%RH (accuracy of ±5%RH at around 25 ° C)
- Output signal: Digital bidirectional single bus

#### 4.3.8.3 Wiring Diagram

- Connect the temperature and humidity sensor to io17.

![Img](../media/couj71.png)

#### 4.3.8.4 Test Code

⚠️ **Import the library `Dht11.zip` first.**

Open `4_3_8_Read_XHT11.ino` in Arduino IDE.

```c++
#include <dht11.h>
#define DHT11PIN 17 

dht11 DHT11; 

void setup(){
  Serial.begin(9600);
  Serial.println("DHT11 TEST PROGRAM ");
  Serial.print("LIBRARY VERSION: ");
  Serial.println(DHT11LIB_VERSION);
  Serial.println();
}

void loop(){
  Serial.println("\n");
  int chk = DHT11.read(DHT11PIN);
  Serial.print("Read sensor: ");
  switch (chk){
    case DHTLIB_OK: Serial.println("OK"); break;
    case DHTLIB_ERROR_CHECKSUM: Serial.println("Checksum error"); break;
    case DHTLIB_ERROR_TIMEOUT: Serial.println("Time out error"); break;
    default: Serial.println("Unknown error"); break;
  }

  Serial.print("Humidity (%): ");
  Serial.println((float)DHT11.humidity, 2);

  Serial.print("Temperature (C): ");
  Serial.println((float)DHT11.temperature, 2);

  Serial.print("Temperature (F): ");
  Serial.println(Fahrenheit(DHT11.temperature), 2);

  Serial.print("Temperature (K): ");
  Serial.println(Kelvin(DHT11.temperature), 2);

  Serial.print("Dew Point (C): ");
  Serial.println(dewPoint(DHT11.temperature, DHT11.humidity));

  Serial.print("Dew PointFast (C): ");
  Serial.println(dewPointFast(DHT11.temperature, DHT11.humidity));

  delay(2000);
}

double Fahrenheit(double celsius) {
      return 1.8 * celsius + 32;
} 

double Kelvin(double celsius){
      return celsius + 273.15;
} 
// http://wahiduddin.net/calc/density_algorithms.htm 
double dewPoint(double celsius, double humidity){
      double A0= 373.15/(273.15 + celsius);
      double SUM = -7.90298 * (A0-1);
      SUM += 5.02808 * log10(A0);
      SUM += -1.3816e-7 * (pow(10, (11.344*(1-1/A0)))-1) ;
      SUM += 8.1328e-3 * (pow(10,(-3.49149*(A0-1)))-1) ;
      SUM += log10(1013.246);
      double VP = pow(10, SUM-3) * humidity;
      double T = log(VP/0.61078); 
      return (241.88 * T) / (17.558-T);
}

//http://en.wikipedia.org/wiki/Dew_point
double dewPointFast(double celsius, double humidity){
      double a = 17.271;
      double b = 237.7;
      double temp = (a * celsius) / (b + celsius) + log(humidity/100);
      double Td = (b * temp) / (a - temp);
      return Td;
}
```

#### 4.3.8.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the serial monitor prints the temperature and humidity values detected by the XHT11 sensor.

![Img](../media/XHT11-photo.jpg)

**Serial monitor outputs:** (baud rate: 9600)

![Img](../media/XHT11data.png)