#pragma once

#include "../Display/SmartCubeDisplay.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

struct Display;

struct Settings
{
    Settings();

    bool isValid() const;
    unsigned long displayRefreshIntervalMs() const;
    void print(Display &display) const;
    bool setValue(const String &name, const String &value);
    bool writeIni(Print &output) const;

    // static const Settings DefaultSettings;
    uint8_t displayRefreshFrequencyHz;
    uint8_t displayColor;
    uint8_t toastColorInverted;
    unsigned int beepFrequencyHz;
    unsigned long beepDurationMs;
    uint32_t testVariable;

    // Persistent settings
    bool perBeepMuted;
    uint8_t perDisplayContrast;
};

} // namespace SmartCube
