#pragma once
using byte = unsigned char;
constexpr byte LOW = 0, HIGH = 1, OUTPUT = 1;
static unsigned long nowMs;
static unsigned long lastOn, lastOff;
static int activations;
static byte level, outputPin;

inline void pinMode(byte pin, byte) { outputPin = pin; }
inline void digitalWrite(byte pin, byte value) {
  if (pin != outputPin) return;
  level = value;
  if (value == HIGH) { ++activations; lastOn = nowMs; }
  else lastOff = nowMs;
}
inline void delay(unsigned long ms) { nowMs += ms; }
struct SerialStub {
  void begin(unsigned long) {}
  void println(const char*) {}
};
static SerialStub Serial;
