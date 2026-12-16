### 5.3.6 Fan

#### 5.3.6.1 Introduction

Here we introduce you a mini fan motor, a common heat-dissipation device that drives the fan to rotate to generate airflow for cooling down. This project covers its working principle, pin functions, circuit design and how to control fan on/off and speed by microcontroller(like ESP32). So you can program to control fan rotating and its speed. 

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the fan to temperature regulation, ventilation system and electronic equipment cooling.

#### 5.3.6.2 Component Knowledge

DC motor works based on electromagnetic induction and Lorentz force. 

Its core includes a stator, a rotor and a commutator. The stator generates a fixed magnetic field, and the rotor (armature) consists of a winding coil, which generates a magnetic field after powering on. When the current enters the rotor coil through the rotor and commutator, the rotor magnetic field interacts with the stator magnetic field, generating a Lorentz force that drives the rotor to rotate. The commutator switches the direction of the current as the rotor rotates, ensuring that the rotor is continuously subjected to forces in the same direction, thus maintaining the rotation. 

Through the action of electromagnetic induction and Lorentz force, DC motor converts electrical energy into mechanical one. 

It is widely used in power tools, electric vehicles and household appliances due to its good speed regulation performance and large starting torque.

![j124](../media/j124.png)

130 Motor is able to adjust speed via PWM. In the process, two pins are needed to be connected for controlling. 

The module is suitable for multiple applications, such as computer heat dissipation and industrial production. What's more it is compact and easy to install, which is very practical.

![Img](../media/cou710.png)

**Schematic Diagram:**

![Img](../media/cou712.png)

The function of the HR1124S chip is to assist in driving the motor. Since the current required by the motor is relatively high, it cannot be driven by a transistor and cannot be directly driven by an IO port. The method to make the motor rotate is straightforward; simply apply voltage across its terminals. The rotation direction varies with the voltage polarity; within the rated voltage range, a higher voltage results in a faster rotation of the motor, while a lower voltage results in a slower rotation, or may even prevent it  from turning. 

There are two control methods: by high/low level(to control rotation and stopping), and by PWM(to control speed).

**Parameters:**

- Operating voltage: DC 5V
- Operating current: (Max)400mA@5V
- Maximum power: 2W
- Rotational speed: (16,000 +10%) turn/min@5V

#### 5.3.6.3 Wiring Diagram

- Connect the IN- pin of the motor to io18, IN+ to io19.

![Img](../media/couj73.png)

#### 5.3.6.4 Test Code

Open `5_3_6_Motor.sb3`.

**Fan Block**

This block controls the rotation of the motor. You only need to set the pin INA and its output levels (this determines the rotation direction), and set the pin INB and its analog output (this determines the rotation speed).

![Img](../media/b18.png)

**Complete Code**

![Img](../media/KidsBlock-code7.png)

#### 5.3.6.5  Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you will see the fan works and changes its rotation direction every 2 seconds.

⚠️ **Intermittent stops exist during changing directions of rotation. The object is to prevent an excessive current at the moment of reversal. Otherwise, a forced reset may occur due to insufficient power supply on the development board.**

![Img](../media/Motor-rotating.gif)

#### 5.3.6.6  Code Explanation

(1) Set the two pins: **INA** and **INB**.

![Img](../media/b19.png)

(2) Set **INA** power level and **INB** analog output.

![Img](../media/b19-1.png)

- When the INA pin is at a high level, the smaller the INB analog output is, the faster the fan will rotate.
- When the INA pin is at a low level, the greater the INB analog output is, the faster the fan will rotate.

(3) Rotate counterclockwise for 2 seconds.

![Img](../media/b19-4.png)

(4) Stop for 2 seconds. The purpose of stopping is to prevent the motor current from being too large at the moment of changing direction, which may cause insufficient power supply to the development board and force it to reset.

![Img](../media/b19-5.png)

(5) Rotate clockwise for 2 seconds.

![Img](../media/b19-6.png)