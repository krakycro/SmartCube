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
    const float adcVoltage = (analogRead(SmartCubeConfig::BatteryAdcPin) / SmartCubeConfig::BatteryAdcMaximum) *
                             SmartCubeConfig::BatteryAdcReferenceVoltage;
    return adcVoltage * (settings.batteryDividerTopOhms + settings.batteryDividerBottomOhms) /
           settings.batteryDividerBottomOhms;
}

inline float readBatteryVoltage()
{
    return readBatteryVoltage(Settings{});
}

inline uint8_t batteryPercentage(float voltage, const Settings &settings)
{
    if (voltage >= settings.batteryVoltageMaximum)
    {
        return 100;
    }
    if (voltage <= settings.batteryVoltageMinimum)
    {
        return 0;
    }
    return static_cast<uint8_t>((voltage - settings.batteryVoltageMinimum) * 100.0f /
                                (settings.batteryVoltageMaximum - settings.batteryVoltageMinimum));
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
