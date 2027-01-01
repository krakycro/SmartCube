#pragma once

#include <Arduino.h>

#include "../Settings/SmartCubeSettings.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

struct BuzzerPacket
{
    unsigned int frequencyHz;
    unsigned long durationMs;
};

class Buzzer
{
  public:
    explicit Buzzer(uint8_t pin = SmartCubeConfig::Buzzer::BuzzerPin);

    void begin();
    void setDefaultBeep(const Settings &settings);
    void setMuted(bool muted);
    unsigned int defaultFrequencyHz() const;
    unsigned long defaultDurationMs() const;
    void beep();
    void beep(unsigned int frequencyHz);
    void beep(unsigned int frequencyHz, unsigned long durationMs);
  private:
    uint8_t _pin;
    unsigned int _defaultFrequencyHz;
    unsigned long _defaultDurationMs;
    bool _isMuted = false;
};

inline void beep(unsigned int frequencyHz = SmartCubeConfig::Buzzer::BeepFrequencyHz,
                 unsigned long durationMs = SmartCubeConfig::Buzzer::BeepDurationMs)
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
