#include "SmartCubeSettings.h"
#include "../Display/SmartCubeDisplay.h"
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace SmartCube
{
namespace
{

bool parseNumber(const String &value, double &number)
{
    const char *start = value.c_str();
    if (*start == '\0' || *start == '-')
    {
        return false;
    }

    char *end           = nullptr;
    errno               = 0;
    const double parsed = strtod(start, &end);
    if (errno == ERANGE || end == start || *end != '\0' || !isfinite(parsed))
    {
        return false;
    }

    number = parsed;
    return true;
}

bool parseInteger(const String &value, unsigned long maximum, unsigned long &number)
{
    double parsed = 0.0;
    if (!parseNumber(value, parsed) || parsed > maximum || parsed != (unsigned long)parsed)
    {
        return false;
    }

    number = (unsigned long)parsed;
    return true;
}

bool writeIntegerLine(Print &output, const char *key, unsigned long value)
{
    return output.print(key) == strlen(key) && output.print('=') == 1 && output.println(value) > 0;
}

bool writeFloatLine(Print &output, const char *key, float value)
{
    return output.print(key) == strlen(key) && output.print('=') == 1 && output.println(value, 3) > 0;
}

} // namespace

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

bool Settings::setValue(const String &name, const String &value)
{
    double number         = 0.0;
    unsigned long integer = 0;

    if (name == "display.refresh_hz")
    {
        if (!parseInteger(value, 60, integer) || integer < 1)
            return false;
        displayRefreshFrequencyHz = static_cast<uint8_t>(integer);
    }
    else if (name == "display.contrast")
    {
        if (!parseInteger(value, 255, integer))
            return false;
        displayContrast = static_cast<uint8_t>(integer);
    }
    else if (name == "buttons.debounce_ms")
    {
        if (!parseInteger(value, 1000, integer))
            return false;
        buttonDebounceMs = integer;
    }
    else if (name == "buttons.long_click_ms")
    {
        if (!parseInteger(value, 10000, integer) || integer < 100)
            return false;
        buttonLongClickMs = integer;
    }
    else if (name == "buzzer.frequency_hz")
    {
        if (!parseInteger(value, 20000, integer) || integer < 20)
            return false;
        beepFrequencyHz = static_cast<unsigned int>(integer);
    }
    else if (name == "buzzer.duration_ms")
    {
        if (!parseInteger(value, 5000, integer) || integer < 1)
            return false;
        beepDurationMs = integer;
    }
    else if (name == "battery.divider_top_ohms")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10000000.0)
            return false;
        batteryDividerTopOhms = static_cast<float>(number);
    }
    else if (name == "battery.divider_bottom_ohms")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10000000.0)
            return false;
        batteryDividerBottomOhms = static_cast<float>(number);
    }
    else if (name == "battery.voltage_maximum")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10.0)
            return false;
        batteryVoltageMaximum = static_cast<float>(number);
    }
    else if (name == "battery.voltage_minimum")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10.0)
            return false;
        batteryVoltageMinimum = static_cast<float>(number);
    }
    else
    {
        return true;
    }

    return true;
}

bool Settings::writeIni(Print &output) const
{
    if (!isValid())
    {
        return false;
    }

    return output.println("[display]") > 0 &&
           writeIntegerLine(output, "refresh_hz", displayRefreshFrequencyHz) &&
           writeIntegerLine(output, "contrast", displayContrast) &&
           output.println("[buttons]") > 0 &&
           writeIntegerLine(output, "debounce_ms", buttonDebounceMs) &&
           writeIntegerLine(output, "long_click_ms", buttonLongClickMs) &&
           output.println("[buzzer]") > 0 &&
           writeIntegerLine(output, "frequency_hz", beepFrequencyHz) &&
           writeIntegerLine(output, "duration_ms", beepDurationMs) &&
           output.println("[battery]") > 0 &&
           writeFloatLine(output, "divider_top_ohms", batteryDividerTopOhms) &&
           writeFloatLine(output, "divider_bottom_ohms", batteryDividerBottomOhms) &&
           writeFloatLine(output, "voltage_maximum", batteryVoltageMaximum) &&
           writeFloatLine(output, "voltage_minimum", batteryVoltageMinimum);
}

} // namespace SmartCube
