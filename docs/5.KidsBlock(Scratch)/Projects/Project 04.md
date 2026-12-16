### 5.3.4 Relay & Water Pump

#### 5.3.4.1 Introduction

Here we introduce you a 5V relay, an electronic switch that can control the on-off of a high-voltage/current circuit by a low voltage, and a water pump, a liquids transporting device that is widely used in agricultural irrigation, aquarium management and industrial fluid control. This project covers thier working principle, pin functions, circuit design and how to control by microcontroller (like ESP32). So you can program to control the water pump by the relay.

Through the experiment, whether you are a beginner or an electronics enthusiast, you can easily apply the relay to control circuits and use the water pump to efficiently deliver liquid in your projects.

#### 5.3.4.2 Component Knowledge

![j153](../media/j153.png)

The water pump deliver liquid from a low pressure area to a high one by motor drive impeller or piston movement. It converts electrical energy into mechanical energy and then into liquid kinetic energy, which is widely used in fields of household, agriculture and industry.

Note: The water pump, like the motor, cannot be driven directly by the IO ports, otherwise the board may be burned out.

**Disassembly diagram of the water pump:**

![j154](../media/j154.png)

**Relay** is a safety switch that controls a high-power circuit via a low-power one. It consists of an electromagnet(controlled by low-power circuit) and a contact(control high-power circuit).  When the electromagnet is energized, it attracts the contact. 

Below is a structure of a commonly used relay:

![Img](../media/cou0101.png)

![Img](../media/cou101.png)

**Pins**:

- V: Positive terminal of the power supply, providing the necessary electrical energy.
- G: Negative terminal of the power supply, together with the positive terminal, forms the current circuit.
- S: Control signal, used to control the on-off state of the relay.
- NO: Normally open, which is open when there is no control signal and closed when there is a signal.
- COM: Common interface, connected to normally open and normally closed interfaces to form contacts.
- NC: Normally close, which is closed when there is no control signal and open when there is a signal.

**Working diagram:**

![j154](../media/j113.png)

A relay comes with one moving contact and two static contacts A and B.

When the switch K is disconnected, no current passes through the relay, and the moving contact is in contact with the B, so the upper part of the circuit is closed. B is called the normally closed contact(NC). It is usually closed, that is, the coil forms a loop without power.

When K is closed, the relay circuit generates magnetic force through the current, and the moving contact connects to A, so the lower half of the circuit is closed. A is called normally open contact(NO). It is usually disconnected, that is, the coil is disconnected without power.

Moving contacts are also known as common contacts (COM).

In simple terms, a relay is a switch. VCC is positive of the power supply, GND is negative, IN is signal input pin, and COM is a common end. NC is normally closed, while NO is normal opened.

Relay, the “automatic switch”, can be compatible with a variety of MCU boards. With relays, MCUs can drive load below 3A, such as LED strip, DC motor and mini water pump. Its interfaces are pluggable, which is easy to use.

**Parameters:**

- Supply voltage: 5V
- Static current: 2mA
- Maximum contact voltage: 250VAC/30VDC
- Maximum current: 10A

**Schematic diagram:**

![Img](../media/couy101.png)


#### 5.3.4.3 Wiring Diagram

- Connect the S pin of the relay to io25, NO to the ESP32 board’s 3V3 pin.

- Connect the red line of the water pump to the relay COM, the black line to the ESP32 board’s GND pin.

![Img](../media/couj101.png)

#### 5.3.4.4 Test Code

Open `5_3_4_Water_Pump.sb3`.

**Relay Block**

Set “HIGH” (a high level is set for that pin, the relay is engaged) or “LOW” (a low level, the relay is disconnected)

![Img](../media/b13.png)

**Complete Code**

![Img](../media/KidsBlock-code5.png)

#### 5.3.4.5 Test Result

Wire up and connect to an external power supply, select the board model (ESP32 Dev Module) and its serial port(COMxx). Click ![Img](../media/upload.png) to upload the code, and you will see the water pump pumps the water for a time.

![Img](../media/Relay-pump.gif)

