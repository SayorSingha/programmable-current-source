// Arduino Uno R3. Reconstructed from the final lab report, pages 2–4.
// Select the setpoint here and upload again. Serial output is read-only.
#include <Arduino.h>
#include <math.h>

const float SETPOINT_MA = 5.0;
const byte PWM_PIN = 5;
const byte SENSE_PIN = A0;

// These constants describe one setup. See docs/calibration.md.
const float ADC_VOLTS = 5.000;
const float FEEDBACK_OHMS = 195.26;
const float DIVIDER_GAIN = 2.999;
const float ZERO_SENSE_VOLTS = 1.62;
const unsigned long SAMPLE_MS = 400;
const int TRIM_LIMIT = 12;

int targetSteps = 0;
int duty = 0;
int startingDuty = 0;
unsigned long lastSample = 0;

float targetMilliamps() {
  // The nominal zero command still requests a small forward current.
  return targetSteps == 0 ? 0.11f : targetSteps * 0.5f;
}

void setCurrent(int steps) {
  targetSteps = steps;
  float senseVolts = ZERO_SENSE_VOLTS
      + targetMilliamps() * FEEDBACK_OHMS / (DIVIDER_GAIN * 1000.0f);
  startingDuty = constrain((int)lroundf(255 * (4 * senseVolts / ADC_VOLTS - 1)), 0, 255);
  duty = startingDuty;
  analogWrite(PWM_PIN, duty);
  lastSample = millis();
}

void setup() {
  pinMode(PWM_PIN, OUTPUT);
  analogReference(DEFAULT);
  setCurrent((int)lroundf(SETPOINT_MA * 2));
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastSample < SAMPLE_MS) return;
  lastSample = millis();

  unsigned int sum = 0;
  for (byte i = 0; i < 16; ++i) sum += analogRead(SENSE_PIN);
  float senseVolts = (sum / 16.0f + 0.5f) * ADC_VOLTS / 1024.0f;
  float measured = (senseVolts - ZERO_SENSE_VOLTS) * DIVIDER_GAIN * 1000.0f / FEEDBACK_OHMS;
  float error = targetMilliamps() - measured;

  if (error > 0.065f && duty < min(255, startingDuty + TRIM_LIMIT)) ++duty;
  if (error < -0.065f && duty > max(0, startingDuty - TRIM_LIMIT)) --duty;
  analogWrite(PWM_PIN, duty);

  Serial.print("Setpoint mA: ");
  Serial.print(targetSteps * 0.5f);
  Serial.print(" Measured mA: ");
  Serial.println(measured, 3);
}
