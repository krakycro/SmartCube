#include "SmartCubeBuzzer.h"

namespace SmartCube {

Buzzer::Buzzer(uint8_t pin) : _pin(pin) {}

void Buzzer::begin() {
    pinMode(_pin, OUTPUT);
}

void Buzzer::beep(unsigned int frequencyHz, unsigned long durationMs) {
    tone(_pin, frequencyHz, durationMs);
}

} // namespace SmartCube
