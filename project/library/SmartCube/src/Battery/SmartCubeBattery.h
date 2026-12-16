#pragma once

#include <Arduino.h>

#include "../SmartCubeConfig.h"

namespace SmartCube {

struct BatteryStatus {
    float voltage;
    uint8_t percentage;
};

inline float readBatteryVoltage() {
    const float adcVoltage =
        (analogRead(SmartCubeConfig::BatteryAdcPin) / SmartCubeConfig::BatteryAdcMaximum) *
        SmartCubeConfig::BatteryAdcReferenceVoltage;
    return adcVoltage *
           (SmartCubeConfig::BatteryDividerTopOhms + SmartCubeConfig::BatteryDividerBottomOhms) /
           SmartCubeConfig::BatteryDividerBottomOhms;
}

inline uint8_t batteryPercentage(float voltage) {
    if (voltage >= SmartCubeConfig::BatteryVoltageMaximum) {
        return 100;
    }
    if (voltage <= SmartCubeConfig::BatteryVoltageMinimum) {
        return 0;
    }
    return static_cast<uint8_t>(
        (voltage - SmartCubeConfig::BatteryVoltageMinimum) * 100.0f /
        (SmartCubeConfig::BatteryVoltageMaximum - SmartCubeConfig::BatteryVoltageMinimum));
}

inline BatteryStatus readBatteryStatus() {
    const float voltage = readBatteryVoltage();
    return {voltage, batteryPercentage(voltage)};
}

} // namespace SmartCube
