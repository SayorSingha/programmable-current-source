# Board setup and calibration

1. Connect a known test resistor across J2 and wire the Uno and ±15 V supply with a shared ground, as shown in the [schematic](../hardware/current-source.pdf). Check that the feedback at TP2 is within the Uno’s analog input range before connecting A0.
2. In the [sketch](../firmware/CurrentSource/CurrentSource.ino), check `ADC_VOLTS` against the Uno’s supply, `FEEDBACK_OHMS` against the measured sum of R8 and R9, and `DIVIDER_GAIN` against `(R10 + R11) / R11`. The report uses 5.000 V, 195.26 Ω and 2.999.
3. Start at a low setpoint. Measure across J2 and divide by the test resistance to get the actual current in amps. Measure TP2 to ground. To set `ZERO_SENSE_VOLTS`, subtract `current_A × FEEDBACK_OHMS / DIVIDER_GAIN` from the TP2 reading. The report uses 1.62 V.
4. Upload the updated sketch and compare the serial reading at 9600 baud with the current calculated from the test resistor. A zero setpoint targets 0.11 mA, so power down before changing the wiring.
