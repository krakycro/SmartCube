#pragma once

#include "../SmartCubeConfig.h"

namespace SmartCube {

struct Settings {
    Settings();

    bool isValid() const;
    unsigned long displayRefreshIntervalMs() const;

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
