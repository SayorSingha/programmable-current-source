#include <cassert>
#include <climits>
#include <cstdio>
#include "../../firmware/CurrentSource/CurrentSource.ino"

#ifdef NDEBUG
#error These tests require assertions.
#endif

void tick(int first, int second) {
    for (int i = 0; i < 16; ++i) samples[i] = i < 8 ? first : second;
    reads = 0;
    nowMs += 399;
    loop();
    assert(reads == 0);
    ++nowMs;
    loop();
    assert(reads == 16);
}

int main() {
    setup();
    // Independent expected counts for the 5 mA command and 1.62 V offset.
    assert(targetMilliamps() == 5.0f && pwm == 142);
    tick(398, 398);
    assert(pwm == 142);
    tick(298, 498);  // Both halves lie outside the deadband. Their mean is 398.
    assert(pwm == 142);
    tick(397, 397);
    assert(pwm == 143);
    tick(399, 399);
    assert(pwm == 142);
    puts("PASS  400 ms cadence, 16-sample mean, PWM 142 at startup, deadband and direction");

    for (int i = 0; i < 30; ++i) tick(0, 0);
    assert(pwm == 154);
    for (int i = 0; i < 40; ++i) tick(1023, 1023);
    assert(pwm == 130);
    puts("PASS  sustained errors stop at PWM 154 and 130");

    nowMs = ULONG_MAX - 200;
    setCurrent(0);
    assert(targetMilliamps() == 0.11f);
    tick(0, 0);
    assert(nowMs == 199);
    puts("PASS  zero command targets 0.11 mA and sampling resumes across timer rollover");
}
