#pragma once

#include <Arduino.h>

#include "../Settings/SmartCubeSettings.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

class Buzzer
{
  public:
    explicit Buzzer(uint8_t pin = SmartCubeConfig::BuzzerPin);

    void begin();
    void setDefaultBeep(const Settings &settings);
    void beep();
    void beep(unsigned int frequencyHz);
    void beep(unsigned int frequencyHz, unsigned long durationMs);

  private:
    uint8_t _pin;
    unsigned int _defaultFrequencyHz;
    unsigned long _defaultDurationMs;
};

inline void beep(unsigned int frequencyHz = SmartCubeConfig::BeepFrequencyHz,
                 unsigned long durationMs = SmartCubeConfig::BeepDurationMs)
{
    static Buzzer defaultBuzzer;
    static bool initialized = false;
    if (!initialized)
    {
        defaultBuzzer.begin();
        initialized = true;
    }
    defaultBuzzer.beep(frequencyHz, durationMs);
}

} // namespace SmartCube
