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

    uint8_t displayRefreshFrequencyHz;
    uint8_t displayContrast;
    unsigned long buttonDebounceMs;
    unsigned long buttonLongClickMs;
    unsigned int beepFrequencyHz;
    unsigned long beepDurationMs;
    float batteryDividerTopOhms;
    float batteryDividerBottomOhms;
    float batteryVoltageMaximum;
    float batteryVoltageMinimum;
};

} // namespace SmartCube
