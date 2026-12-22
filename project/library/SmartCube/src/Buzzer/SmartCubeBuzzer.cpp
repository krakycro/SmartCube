#include "SmartCubeBuzzer.h"

namespace SmartCube
{

Buzzer::Buzzer(uint8_t pin)
    : _pin(pin), _defaultFrequencyHz(SmartCubeConfig::BeepFrequencyHz),
      _defaultDurationMs(SmartCubeConfig::BeepDurationMs)
{
}

void Buzzer::begin()
{
    pinMode(_pin, OUTPUT);
}

void Buzzer::setDefaultBeep(const Settings &settings)
{
    _defaultFrequencyHz = settings.beepFrequencyHz;
    _defaultDurationMs  = settings.beepDurationMs;
}

void Buzzer::beep()
{
    beep(_defaultFrequencyHz, _defaultDurationMs);
}

void Buzzer::beep(unsigned int frequencyHz)
{
    beep(frequencyHz, _defaultDurationMs);
}

void Buzzer::beep(unsigned int frequencyHz, unsigned long durationMs)
{
    tone(_pin, frequencyHz, durationMs);
}

} // namespace SmartCube
