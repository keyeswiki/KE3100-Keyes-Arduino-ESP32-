### 4.3.5 Servo

#### 4.3.5.1 Introduction

Here we introduce you a servo, a type of motor that can precisely control angles and is widely used in robots, remote control models, and automation equipment. This project covers its working principle, pin functions, circuit design and how to set rotation angle by microcontroller(like ESP32). So you can program to precisely control positions and smoothly rotating. 

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the servo to rotate or even collaboratively work.

#### 4.3.5.2 Component Knowledge

![Img](../media/servo.png)

**Working principle**: We drive the servo via duty cycle of PWM signals. A cycle of a standard PWM is fixed to 20ms (that is, frequency is 50Hz). Theoretically, pulse width ranges within 1ms ~ 2ms. Yet in face, it is 0.5ms ~ 2.5ms, which corresponds linearly to 0° ~ 180° of the servo. The angle may vary from servos of different brands after receiving the same signal.

**Pins:**

![j119](../media/j119.png)

- **GND:** ground, in brown
- **VCC:** for +5v power supply, in red
- **S:** for signal pin, PWM signal control, in orange.

**Internal structure:**

![Img](../media/cou61.png)

① Signal(S): It receives the control signal from microcontroller. 

② Potentiometer: the feedback part of the Servo. It measures the position of output shaft.

③ Embedded board (Internal controller): the core of the Servo. It processes external control signal and the feedback signal of position and drives the Servo. 

④ DC motor: the execution part. It outputs speed, torque and position. 

⑤ Gear system: It scales the outputs from motor to the final output Angle according to a certain transmission ratio.

**Drive the Servo:**

Signal(S) receives PWM to control the output of Servo, and **the position of output shaft directly relies on the duty cycle of PWM**. 

For instance (a 180° servo):

- If we send a signal with pulse width of 1.5ms to Servo, its shaft(horn) will revolves to the middle position(90°);
- If pulse width = `0.5ms`, the shaft turns to its minimum(0°);
- If pulse width = `2.5ms`, the shaft turns to its maximum(180°).

![img](../media/cou62.png)

The period of a Servo usually lasts 20ms and it produce pulses at a frequency of `50Hz`. Most servos work normally at 40~200Hz. 

The maximum angle varies from the types of Servos. Some are 170° while some are only 90°. In spite of this, Servos usually will move a half (of the maximum) if they receive a signal with pulse width of 1.5ms.

#### 4.3.5.3 Wiring Diagram

- Connect the Servo to io26.

![Img](../media/couj61.png)

#### 4.3.5.4 Test Code

⚠️ **Import the library `ESP32Servo.zip` saved in the folder `Arduino_libraries` in Arduino IDE.**

Open `4_3_5_Servo.ino` in Arduino IDE.

```c++
#include <ESP32Servo.h> 
Servo myservo; 

int pos = 0; 
int servoPin = 26;
                
void setup() {
  myservo.attach(servoPin);  
  myservo.write(180);
  delay(1000);
}

void loop() {
  for (pos = 180; pos >= 80; pos -= 1) {
    myservo.write(pos);   
    delay(15);  
  }
  for (pos = 80; pos <= 180; pos += 1) {
    myservo.write(pos); 
    delay(15);  
  }
}
```
#### 4.3.5.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/cou0.png) to upload the code, and you will see the feed box is slowly opened and then closed ,which is controllable. 

**NOTE: SG90 servo can rotate 180°. As the feeding box is small, 100° of rotation is enough to completely close the box.**

- 80°: fully open
- 120°: half open
- 180°: close

![Img](../media/cou63.gif)

⚠️ **ATTENTION**

**Do not put your fingers into the box to avoid nipping! **

**Do not block the door with something to avoid damaging servo!**