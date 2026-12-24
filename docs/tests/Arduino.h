#pragma once
// Only the calls used by the sketch are modeled. No analog circuit is simulated.
#include <algorithm>
#include <array>
#include <cassert>
using byte = unsigned char;
using std::min;
using std::max;
constexpr int A0 = 14, OUTPUT = 1, DEFAULT = 1;
int constrain(int n, int lo, int hi) { return min(hi, max(lo, n)); }

unsigned long nowMs = 0;
int reads = 0, pwm = -1;
std::array<int, 16> samples{};
unsigned long millis() { return nowMs; }
void pinMode(int pin, int mode) { assert(pin == 5 && mode == OUTPUT); }
void analogReference(int ref) { assert(ref == DEFAULT); }
void analogWrite(int pin, int value) {
    assert(pin == 5 && value >= 0 && value <= 255);
    pwm = value;
}
int analogRead(int pin) {
    assert(pin == A0);
    return samples.at(reads++);
}
struct SerialStub {
    void begin(int baud) { assert(baud == 9600); }
    template<class... T> void print(T...) {}
    template<class... T> void println(T...) {}
} Serial;
