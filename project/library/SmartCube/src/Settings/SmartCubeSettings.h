#pragma once

#include "../Display/SmartCubeDisplay.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

struct Settings
{
    Settings();

    bool isValid() const;
    unsigned long displayRefreshIntervalMs() const;
    void print(Display &display) const;
    bool setValue(const String &name, const String &value);
    bool writeIni(Print &output) const;

    uint8_t displayRefreshFrequencyHz;
    uint8_t displayContrast;
    uint8_t displayColor;
    unsigned int beepFrequencyHz;
    unsigned long beepDurationMs;
};

} // namespace SmartCube
