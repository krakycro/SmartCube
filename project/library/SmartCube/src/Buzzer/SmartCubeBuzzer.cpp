#include "SmartCubeBuzzer.h"

namespace SmartCube
{

Buzzer::Buzzer(uint8_t pin)
    : _pin(pin),
      _defaultFrequencyHz(SmartCubeConfig::Buzzer::BeepFrequencyHz),
      _defaultDurationMs(SmartCubeConfig::Buzzer::BeepDurationMs),
      _isMuted(SmartCubeConfig::Buzzer::BeepMuted)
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
    _isMuted            = settings.perBeepMuted;
}

void Buzzer::setMuted(bool muted)
{
    _isMuted = muted;
}

unsigned int Buzzer::defaultFrequencyHz() const
{
    return _defaultFrequencyHz;
}

unsigned long Buzzer::defaultDurationMs() const
{
    return _defaultDurationMs;
}

void Buzzer::beep()
{
    if (!_isMuted)
    {
        beep(_defaultFrequencyHz, _defaultDurationMs);
    }
}

void Buzzer::beep(unsigned int frequencyHz)
{
    if (!_isMuted)
    {
        beep(frequencyHz, _defaultDurationMs);
    }
}

void Buzzer::beep(unsigned int frequencyHz, unsigned long durationMs)
{
    if (!_isMuted)
    {
        tone(_pin, frequencyHz, durationMs);
    }
}

} // namespace SmartCube
