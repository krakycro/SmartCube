#pragma once

#include <Arduino.h>

#include "../Settings/SmartCubeSettings.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

struct BatteryStatus
{
    float voltage;
    uint8_t percentage;
};

inline float readBatteryVoltage(const Settings &settings)
{
    const float adcVoltage = (analogRead(SmartCubeConfig::BatteryAdcPin) / SmartCubeConfig::BatteryAdcMaximum)
                             * SmartCubeConfig::BatteryAdcReferenceVoltage;
    return adcVoltage
           * (SmartCubeConfig::BatteryDividerTopOhms + SmartCubeConfig::BatteryDividerBottomOhms)
           / SmartCubeConfig::BatteryDividerBottomOhms;
}

inline float readBatteryVoltage()
{
    return readBatteryVoltage(Settings{});
}

inline uint8_t batteryPercentage(float voltage, const Settings &settings)
{
    if (voltage >= SmartCubeConfig::BatteryVoltageMaximum)
    {
        return 100;
    }
    if (voltage <= SmartCubeConfig::BatteryVoltageMinimum)
    {
        return 0;
    }
    return static_cast<uint8_t>((voltage - SmartCubeConfig::BatteryVoltageMinimum)
                                * 100.0f
                                / (SmartCubeConfig::BatteryVoltageMaximum - SmartCubeConfig::BatteryVoltageMinimum));
}

inline uint8_t batteryPercentage(float voltage)
{
    return batteryPercentage(voltage, Settings{});
}

inline BatteryStatus readBatteryStatus(const Settings &settings)
{
    const float voltage = readBatteryVoltage(settings);
    return {voltage, batteryPercentage(voltage, settings)};
}

inline BatteryStatus readBatteryStatus()
{
    return readBatteryStatus(Settings{});
}

} // namespace SmartCube
