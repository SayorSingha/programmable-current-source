# Testing the control loop on a computer

This C++ test harness checks the firmware with simulated inputs. The ±0.25 mA result came from the hardware demo.

From the project root, run

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Idocs/tests docs/tests/controller.cpp -o build/controller
./build/controller
```

[Arduino.h](Arduino.h) supplies a clock, a list of ADC readings and a variable to store the last PWM value. [controller.cpp](controller.cpp) includes the actual sketch and calls its setup and loop functions.

| Check | Expected behavior |
| --- | --- |
| Timing | At 399 ms the sketch takes no readings. At 400 ms it takes 16. |
| Averaging | Eight readings of 298 and eight of 498 average to 398. At the 5 mA default, this leaves the PWM count at 142. |
| Direction | A reading of 397 raises the count by one. A reading of 399 lowers it by one. |
| Limits | Repeated low readings stop at 154. Repeated high readings stop at 130. Both are 12 counts from the initial 142. |
| Zero and timer rollover | A zero command selects 0.11 mA. The next update still runs when the unsigned timer wraps around. |

The harness was developed with Codex after hardware testing. It supplies the readings directly. It cannot establish physical accuracy, ripple or settling time.
