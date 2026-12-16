#include "SmartCubeBuzzer.h"

namespace SmartCube {

Buzzer::Buzzer(uint8_t pin)
    : _pin(pin),
      _defaultFrequencyHz(SmartCubeConfig::BeepFrequencyHz),
      _defaultDurationMs(SmartCubeConfig::BeepDurationMs) {}

void Buzzer::begin() {
    pinMode(_pin, OUTPUT);
}

void Buzzer::setDefaultBeep(unsigned int frequencyHz, unsigned long durationMs) {
    _defaultFrequencyHz = frequencyHz;
    _defaultDurationMs = durationMs;
}

void Buzzer::beep() {
    beep(_defaultFrequencyHz, _defaultDurationMs);
}

void Buzzer::beep(unsigned int frequencyHz) {
    beep(frequencyHz, _defaultDurationMs);
}

void Buzzer::beep(unsigned int frequencyHz, unsigned long durationMs) {
    tone(_pin, frequencyHz, durationMs);
}

} // namespace SmartCube
