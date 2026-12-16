### 4.4.12 Voice Control Smart Farm

***Pay attention! Do not overflow water from plastic pools in experiments. Spilling water on other sensors may cause not only a short circuit to disturb normal operations but also heat generation and even explosion. Do be extra careful! Especially for younger users, please operate with your parents. To guarantee security, please obey guidance and safety regulations.***

![Img](../media/cou1210.jpg)

#### 4.4.12.1 Introduction

In this project experiment, we control all sensor modules through the ESP32 board, and conduct real-time voice announcements of the temperature and humidity, water level in the pool, soil humidity, light intensity, distance and rainfall volume of the smart farm. Meanwhile, it can control LED for lighting, water pump for irrigation, feed box for feeding, and motor for cooling down and music playback, etc.

![Img](../media/cou122.png)

#### 4.4.12.2 Wiring Diagram

⚠️ **You do not need to disassemble the smart farm and re-connect the module. Here this disgram will be convenient for you to program and write code.**

|  #   |                  Module                   |       ESP32 board S pin       | ESP32 board V pin | ESP32 board G pin |
| :--: | :---------------------------------------: | :---------------------------: | :---------------: | :---------------: |
|  1   |                    fan                    |    io18(IN-) \| io19(IN+)     |         V         |         G         |
|  2   |             ultrasonic module             |   io14(TRIG) \| io13(ECHO)    |         V         |         G         |
|  3   |              LCD1602 module               | I2C（SDA(io21) \| SCL(io22)） |         V         |         G         |
|  4   | XHT11temperature<br />and humidity sensor |             io17              |         V         |         G         |
|  5   |               steam sensor                |             io35              |         V         |         G         |
|  6   |               photoresistor               |             io34              |         V         |         G         |
|  7   |                   servo                   |             io26              |         V         |         G         |
|  8   |              passive buzzer               |             io16              |         V         |         G         |
|  9   |                    LED                    |             io27              |         V         |         G         |
|  10  |            water level sensor             |             io33              |         V         |         G         |
|  11  |           soil humidity sensor            |             io32              |         V         |         G         |
|  12  |           relay and water pump            |             io25              |         V         |         G         |
|  13  |         Intelligent voice module          |    io23(RXD) \| io5(TXD)      |         V         |          G        |

#### 4.4.12.3 Code Flow

![Img](../media/flo55.png)

#### 4.4.12.4 Test Code

Open `5_4_12_Voice-Controll-Smart-Farm.sb3`.

⚠️ **The threshold in the code can be modifies according to actual conditions.**

![Img](../media/ASZCD12.png)

#### 4.4.12.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and insert the soil humidity sensor into a potted plant and put water into the plastic box. The LCD1602 will display “Voice Control Smart Farm”.

![Img](../media/AWD11.jpg)

Say hello to the house to activate the Xiaozhi, and you can say command words such as “turn on the light” / “I’m back”, and it replies you lights on. Say “turn the light up”, and it replies lights turning up; Say “turn the light down”, and it replies lights turning down. Say words such as “turn off the light” / “I’m out”, and it replies you lights out.

Say words like “turn on the fan”, and it replies you and the fan starts to work. Say “speed up”, and the fan will rotate faster; Say “slow down”, the fan will rotate slower. When you say words like “turn off the fan”, it will also answer you with the fan stopping.

Say words like “play some music” or “stop the music”, and the buzzer will work in accordance with your instructions.

When you ask the smart farm to feed or not to feed, it will make a responce and the feed box will open or close.

Ask what the current temperature or/and humidity value is. It will broadcast the temperature value in Celsius and the humidity in percentage: “The temperature/humidity is being read” + “The current temperature/humidity is” + “*the detected value of the XHT11 sensor*”.

Ask what the current light intensity is, and the voice module will voice announce its analog value: “The light intensity is being read” + “The current light intensity is” + “*the detected analog value of the photoresistor*”.

Simialrly, when you ask the smart farm to tell you the current rain volume(percentage), the distance(cm), the soil humidity(percentage) and the water level(analog value), it will answer according to your question(s).

When the detected soil humidity value is lower than the set threshold, while the water level value is higher than its threshold, the buzzer alarms for a need of irrigation. At this time, you can order the smart farm to irrigate, and the water pump will work.