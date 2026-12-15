# LiFi with Adaptive Threshold

A small LiFi (Light Fidelity) project: sending text from one Arduino to another using light, with a receiver that adjusts itself to the brightness of the room.

## What is the problem?

In LiFi, data is sent by switching a light on and off very fast. The receiver decides if each flash is a 1 or a 0 by comparing the light level to a **threshold** (a cut-off value).

Many existing LiFi designs use a **fixed threshold**. When sunlight or room lights change the brightness, the fixed cut-off becomes wrong and the receiver reads wrong data.

## Our idea

The receiver **learns the lowest and highest light levels it sees** and keeps the threshold **halfway between them**. When the room gets brighter or darker, the threshold moves with it.

## How it works

- **Transmitter:** an Arduino switches a light source (LED, then a laser diode) on and off to send text such as "hello".
- **Data format:** one start bit, 8 data bits, one stop bit for each character.
- **Manchester coding:** each bit is sent as a change from on to off or off to on. This makes the signal easier to read when the brightness is not steady.
- **Receiver:** an Arduino reads an LDR (light dependent resistor) through a voltage divider on pin A0, applies the adaptive threshold, and prints the decoded text on the Serial Monitor.

## Hardware

| Part | Use |
|---|---|
| Arduino board x2 | Transmitter and receiver |
| 650 nm laser diode module (HW-493) | Transmitter light source |
| LED | First transmitter light source |
| LDR | Receiver sensor |
| 10k ohm resistor | Voltage divider with the LDR |
| Breadboard and jumper wires | Connections |

## Wiring (receiver)

- LDR between 5V and A0
- 10k resistor between A0 and GND
- Make sure all GND wires are firmly connected (a loose GND caused our first failures)

## Results

- With the LED, the link worked only at a very short distance (about 1 cm) and failed under bright room light.
- With the laser diode and Manchester coding, the link gave the expected output.
- Text sent: "hello"

## Limitations

- The LDR is slow, so the data rate is low.
- Strong light directly on the receiver can still disturb it.
- Planned improvement: replace the LDR with a photodiode and transimpedance amplifier for faster response.


## How to run

1. Wire the transmitter and receiver as described above.
2. Upload the transmitter code to one Arduino and the receiver code to the other (Arduino IDE).
3. Open the Serial Monitor on the receiver at the baud rate set in the code.
4. Point the light source at the LDR and watch the decoded text appear.


## Status

Prototype completed. Paper under submission.
