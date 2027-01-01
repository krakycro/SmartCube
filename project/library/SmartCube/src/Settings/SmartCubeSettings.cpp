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
      displayColor(SmartCubeConfig::OledColor),
      toastColorInverted(SmartCubeConfig::ToastColorInverted),
      beepFrequencyHz(SmartCubeConfig::Buzzer::BeepFrequencyHz),
      beepDurationMs(SmartCubeConfig::Buzzer::BeepDurationMs),
      testVariable(SmartCubeConfig::TestVariable),
      // No need to initialize persistent settings here; they will be loaded from EEPROM or set to defaults elsewhere
      perDisplayContrast(SmartCubeConfig::OledContrast)

{
}

bool Settings::isValid() const
{
    return displayRefreshFrequencyHz >= 1
           && displayRefreshFrequencyHz <= 60
           && beepFrequencyHz >= 20
           && beepFrequencyHz <= 20000
           && beepDurationMs >= 1
           && beepDurationMs <= 5000
           && testVariable >= 1
           && testVariable <= 10000;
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
    display.println(perDisplayContrast);
    display.print("Beep: ");
    display.print(beepFrequencyHz);
    display.print("Hz ");
    display.print(beepDurationMs);
    display.println("ms");
    display.print("Toast Inverted: ");
    display.println(toastColorInverted);
    display.print("Test Variable: ");
    display.println(testVariable);
}

bool Settings::setValue(const String &name, const String &value)
{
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
        perDisplayContrast = static_cast<uint8_t>(integer);
    }
    else if (name == "display.toast_inverted")
    {
        if (value == "false" || value == "0")
        {
            toastColorInverted = 0;
        }
        else
        {
            toastColorInverted = 1;
        }
    }
    else if (name == String(SmartCubeConfig::BuzzerName) + ".frequency_hz")
    {
        if (!parseInteger(value, 20000, integer) || integer < 20)
            return false;
        beepFrequencyHz = static_cast<unsigned int>(integer);
    }
    else if (name == String(SmartCubeConfig::BuzzerName) + ".duration_ms")
    {
        if (!parseInteger(value, 5000, integer) || integer < 1)
            return false;
        beepDurationMs = integer;
    }
    else if (name == "test.variable")
    {
        if (!parseInteger(value, 10000, integer) || integer < 1)
            return false;
        testVariable = static_cast<uint32_t>(integer);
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

    return output.println("[display]") > 0
           && writeIntegerLine(output, "refresh_hz", displayRefreshFrequencyHz)
           && writeIntegerLine(output, "contrast", perDisplayContrast)
           && writeIntegerLine(output, "toast_inverted", toastColorInverted)
           && output.println("[" + String(SmartCubeConfig::BuzzerName) + "]") > 0
           && writeIntegerLine(output, "frequency_hz", beepFrequencyHz)
           && writeIntegerLine(output, "duration_ms", beepDurationMs)
           && output.println("[test]") > 0
           && writeIntegerLine(output, "variable", testVariable);
}

} // namespace SmartCube
