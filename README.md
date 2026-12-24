# Programmable current source

An LED and a resistor can draw very different currents from the same voltage supply. I wanted to set the current once and have the circuit adjust the voltage across the load automatically. The design challenge was to keep the wiring simple while holding the output within **±0.25 mA** of the selected current.

I designed the schematic in KiCad, wired the prototype and wrote the Arduino Uno firmware. Two LM741 op-amps handle continuous regulation. The Uno sets the reference and corrects residual error using measurements from the circuit. That split lets the analog circuit respond between firmware updates.

The prototype **met the ±0.25 mA tolerance** during the bench demonstration with a 1.62 V sense offset. The firmware accepts settings from 0 to 10 mA in 0.5 mA steps. The zero setting targets 0.11 mA.

![Current source on the breadboard with the LED connected](media/breadboard.jpg)

*Breadboard prototype with the LED connected as the load.*

## Architecture

The load connects at **J2** on the [schematic](hardware/current-source.pdf). U2 holds one side near 5 V. U1 adjusts the other side to keep the current steady as the load changes.

```mermaid
flowchart LR
    D["D5 PWM"] --> F["RC filter"] --> A["U1"]
    A --> L["J2 load"] --> S["U2 and R8/R9"]
    S --> V["Divider"] --> A
    V --> I["A0"] --> T["PWM trim"] --> D
```

The RC filter smooths the pulses from D5 into a reference voltage. R8 and R9 carry the load current. A voltage divider scales U2’s output for the Uno’s A0 input.

Every 400 ms, the Uno averages 16 readings. When the error exceeds 0.065 mA in either direction, the firmware changes the PWM setting by one count. I capped the adjustment at 12 counts either side of the starting value to limit how far the PWM setting could drift if the load came loose.

![Two-LM741 feedback schematic showing the load connector, PWM filter and ADC divider](hardware/current-source.png)

*The load sits at J2 between the two op-amp stages. TP1 is the filtered PWM reference and TP2 is the ADC feedback node.*

[KiCad source](hardware/current-source.kicad_sch)

## Bench verification

I checked voltage drops across the feedback path to distinguish the two 100 Ω sense resistors, R8 and R9, from the external load at J2. This isolated an open load connection during bring-up.

I verified the ±0.25 mA requirement during the demonstration. I did not log individual readings by load, so the meter photo documents one operating point.

![Bench meter displaying 10.12672 mA DC](media/meter.jpg)

*One bench reading. The setpoint and load were not recorded with this photo.*

## Calibration and firmware checks

The firmware converts the averaged ADC reading into a voltage at TP2. It subtracts the 1.62 V offset, reverses the divider scaling and divides by the measured sense resistance to estimate current.

```text
current_mA = (TP2_volts − 1.62) × 2.999 × 1000 / 195.26
```

The 0.065 mA correction threshold determines when the firmware adjusts the output. The ±0.25 mA tolerance describes the accuracy required of the complete circuit.

## Reproduce the build

I used an Uno R3 and ±15 V supplies for the op-amps. The [reconstructed firmware](firmware/CurrentSource/CurrentSource.ino) uses the demonstration offset of 1.62 V and defaults to 5.0 mA. Check the [calibration](docs/calibration.md) for your board.

Open the sketch in Arduino IDE, set `SETPOINT_MA` in 0.5 mA steps and upload it to the Uno. The serial monitor runs at 9600 baud. **At a setting of zero, the firmware targets 0.11 mA.** The zero setting doesn’t switch the output off.

## Test the firmware without a board

The [C++ host test](docs/tests/controller.cpp) checks update timing, averaging, correction direction, PWM limits and timer rollover with simulated ADC inputs. At the default 5 mA setting, the test checks that PWM starts at 142 and stays between 130 and 154 under sustained error. See the [test commands and expected behavior](docs/tests/README.md).

## Repository structure

```text
README.md
docs/
  calibration.md
docs/tests/
  Arduino.h
  README.md
  controller.cpp
firmware/CurrentSource/
  CurrentSource.ino
hardware/
  current-source.kicad_sch
  current-source.pdf
  current-source.png
media/
  breadboard.jpg
  meter.jpg
```
