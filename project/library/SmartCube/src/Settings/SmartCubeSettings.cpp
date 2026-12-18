#include "SmartCubeSettings.h"
#include "../Display/SmartCubeDisplay.h"

namespace SmartCube
{

Settings::Settings()
    : displayRefreshFrequencyHz(SmartCubeConfig::DisplayRefreshFrequencyHz),
      displayContrast(SmartCubeConfig::OledContrast), buttonDebounceMs(SmartCubeConfig::ButtonDebounceMs),
      buttonLongClickMs(SmartCubeConfig::ButtonLongClickMs), beepFrequencyHz(SmartCubeConfig::BeepFrequencyHz),
      beepDurationMs(SmartCubeConfig::BeepDurationMs), batteryDividerTopOhms(SmartCubeConfig::BatteryDividerTopOhms),
      batteryDividerBottomOhms(SmartCubeConfig::BatteryDividerBottomOhms),
      batteryVoltageMaximum(SmartCubeConfig::BatteryVoltageMaximum),
      batteryVoltageMinimum(SmartCubeConfig::BatteryVoltageMinimum)
{
}

bool Settings::isValid() const
{
    return displayRefreshFrequencyHz >= 1 && displayRefreshFrequencyHz <= 60 && buttonDebounceMs <= 1000 &&
           buttonLongClickMs >= 100 && buttonLongClickMs <= 10000 && beepFrequencyHz >= 20 &&
           beepFrequencyHz <= 20000 && beepDurationMs >= 1 && beepDurationMs <= 5000 && batteryDividerTopOhms > 0.0f &&
           batteryDividerTopOhms <= 10000000.0f && batteryDividerBottomOhms > 0.0f &&
           batteryDividerBottomOhms <= 10000000.0f && batteryVoltageMinimum > 0.0f &&
           batteryVoltageMaximum > batteryVoltageMinimum && batteryVoltageMaximum <= 10.0f;
}

unsigned long Settings::displayRefreshIntervalMs() const
{
    return 1000UL / displayRefreshFrequencyHz;
}

void Settings::print(Display &display) const
{
    display.print("Refresh: ");
    display.print(displayRefreshFrequencyHz);
    display.println("Hz");
    display.print("Contrast: ");
    display.println(displayContrast);
    display.print("Debounce: ");
    display.print(buttonDebounceMs);
    display.println("ms");
    display.print("Long click: ");
    display.print(buttonLongClickMs);
    display.println("ms");
    display.print("Beep: ");
    display.print(beepFrequencyHz);
    display.print("Hz ");
    display.print(beepDurationMs);
    display.println("ms");
    display.print("Div: ");
    display.print(batteryDividerTopOhms / 1000.0f, 1);
    display.print('/');
    display.print(batteryDividerBottomOhms / 1000.0f, 1);
    display.println("k");
    display.print("Batt: ");
    display.print(batteryVoltageMinimum, 1);
    display.print('-');
    display.print(batteryVoltageMaximum, 1);
    display.println('V');
}

} // namespace SmartCube
