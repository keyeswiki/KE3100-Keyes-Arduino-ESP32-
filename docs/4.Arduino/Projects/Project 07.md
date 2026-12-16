### 4.3.7 Ultrasonic Sensor

#### 4.3.7.1 Introduction

Here we introduce you a ultrasonic sensor, a kind of ultrasonic distance measurer that is widely used in obstacle avoidance and detection. This project covers its working principle, pin functions, circuit design and how to detect distance by microcontroller(like ESP32). So you can program to measure distance in real-time, detect obstacles, and filter and calibrate data.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the ultrasonic sensor to perceive accurate distances.

#### 4.3.7.2 Component Knowledge

The ultrasonic module detects obstacles. It mainly adopts CS100A chip and can be compatible with both 3.3V and 5V.

In this ultrasonic ranging system, we firstly program on MCU(ESP32 development board) to generate an original square wave and drive the ultrasonic module to emit it. Immediately, the module calculates the distance to the object after receiving the reflected wave(Echo) amplified and shaped by the circuit. Herein, it records the duration of emission and reflection and calculates the distance according to the time difference.

**Parameters:**

- Operating voltage: DC 3.3V~5V
- Static current: <2mA
- Working current: 50mA~100mA, normally 65mA
- Maximum power: 0.5W
- Maximum detection distance: 3 meters
- Blind spot: Less than 4cm
- Sensing Angle: No more than 15 degrees
- Trigger input signal: 10us TTL pulse

**Working principle:**

The most common ultrasonic ranging method is the echo detection. When a pulse voltage is triggered (MCU sends a high level to the Trig pin), the chip in the ultrasonic transmitter will vibrate to generate ultrasonic waves. As long as the emitter emits these waves towards certain direction, the counter start to count. Waves travel and reflect back once encountering an obstacle (Echo pin sends a high level to MCU). Then the counter will stop counting when the receiver receives the ultrasonic waves coming back.

The ultrasonic wave is also sound wave, and its speed of sound V is related to temperature. Generally, it travels 340m/s in the air. According to time(t), we can calculate the distance(s) from the emitting spot to the obstacle: s=340t/2.

![Img](../media/j129.png)

The HC-SR04 ultrasonic sensor can detect distance of 2cm-3m without direct contact, and its accuracy can reach as high as 3mm.

The module includes an ultrasonic transmitter, receiver and control circuit. 

(1) First pull down the TRIG, and then trigger it with at least 10us high level signal;

(2) After triggering, the module will automatically transmit eight 40KHZ square waves, and automatically detect whether there is a signal to return.

(3) If there is a signal returned back, through the ECHO to output a high level, the duration time of high level is actually the time from emission to reception of ultrasonic.

(4) Distance = (high level time x speed of sound (340M/S)) / 2

![Img](../media/j130.png)

⚠️ **ATTENTION:**

This module should not be powered on when connecting. If necessary, connect GND first.

The area of the object to be measured should be at least 0.5m² and as flat as possible. Otherwise, it will affect the result.

#### 4.3.7.3 Wiring Diagram

- Connect the Echo of Ultrasonic module to io13 and Trig to io14.

![Img](../media/couj62.png)

#### 4.3.7.4 Test Code

Open `4_3_7_Read_Distance.ino` in Arduino IDE.

```c++
const int trigPin = 14;
const int echoPin = 13;

float readSensorData();

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("Ultrasonic sensor:");  
}

void loop() {
  float distance = readSensorData();
  Serial.print("distance: ");
  Serial.print(distance);   
  Serial.println(" cm");
  delay(100);
}

float readSensorData() {
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  unsigned long microsecond = pulseIn(echoPin, HIGH);
  float distance = microsecond / 29.00 / 2;
  return distance;
}
```

#### 4.3.7.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and click ![Sarial](../media/Sarial.png) to open the serial monitor to set baud rate to `9600`. You can see the detected distances on it.

![Img](../media/csb-photo.jpg)

**Serial monitor outputs:** (baud rate: 9600)

![Img](../media/Distance.png)

#### 4.3.7.6 Code Explanation

```c
Serial.begin(9600);    // set baud rate to 9600
```

- Function: Initiate serial communication of Arduino
- Parameter: 9600 indicates the data transmission rate (bits per second), and the general baud rate is 9600 or 115200
- It must be placed within the setup() function
- Data output needs to be done in conjunction with Serial.print()

-------

```c
val = digitalRead(echoPin);  // rval
```

- `digitalRead()` → Read LOW or HIGH: [digitalRead() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/digital-io/digitalread/)
- `echoPin` → echoPin of ultrasonic sensor
- `val` → the stored value

-------

```c
Serial.print(distance);
```

Print the value of `distance` in the same line.

---------

```c
Serial.println("Ultrasonic sensor"); 
```

Print “Ultrasonic sensor” in a new line.

---------

```c
float distance = readSensorData();  
```

Define a variable value of type float named distance, which can store decimals

[float | Arduino Documentation](https://docs.arduino.cc/language-reference/en/variables/data-types/float/)

------------

```c
float readSensorData() {
    ...
}
```

Ultrasonic ranging function.

---------------

```c
delayMicroseconds(2);
```

Delay function: [delayMicroseconds() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/time/delayMicroseconds/)

1s = 1000ms ； 1ms = 1000us

--------------

```c
unsigned long microsecond = pulseIn(echoPin, HIGH);
```

Pin pulse reading function: [pulseIn() | Arduino Documentation](https://docs.arduino.cc/language-reference/en/functions/advanced-io/pulseIn/)

----------

```c
return distance;
```

Return function: [return | Arduino Documentation](https://docs.arduino.cc/language-reference/en/structure/control-structure/return/)
