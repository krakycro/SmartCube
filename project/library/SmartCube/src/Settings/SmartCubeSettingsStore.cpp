#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "SmartCubeSettingsStore.h"

namespace SmartCube
{
namespace
{

const char *const SettingsFilePath  = "/smartcube.ini";
const char *const TemporaryFilePath = "/smartcube.ini.tmp";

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

bool setValue(Settings &settings, const String &name, const String &value)
{
    double number         = 0.0;
    unsigned long integer = 0;

    if (name == "display.refresh_hz")
    {
        if (!parseInteger(value, 60, integer) || integer < 1)
            return false;
        settings.displayRefreshFrequencyHz = static_cast<uint8_t>(integer);
    }
    else if (name == "display.contrast")
    {
        if (!parseInteger(value, 255, integer))
            return false;
        settings.displayContrast = static_cast<uint8_t>(integer);
    }
    else if (name == "buttons.debounce_ms")
    {
        if (!parseInteger(value, 1000, integer))
            return false;
        settings.buttonDebounceMs = integer;
    }
    else if (name == "buttons.long_click_ms")
    {
        if (!parseInteger(value, 10000, integer) || integer < 100)
            return false;
        settings.buttonLongClickMs = integer;
    }
    else if (name == "buzzer.frequency_hz")
    {
        if (!parseInteger(value, 20000, integer) || integer < 20)
            return false;
        settings.beepFrequencyHz = static_cast<unsigned int>(integer);
    }
    else if (name == "buzzer.duration_ms")
    {
        if (!parseInteger(value, 5000, integer) || integer < 1)
            return false;
        settings.beepDurationMs = integer;
    }
    else if (name == "battery.divider_top_ohms")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10000000.0)
            return false;
        settings.batteryDividerTopOhms = static_cast<float>(number);
    }
    else if (name == "battery.divider_bottom_ohms")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10000000.0)
            return false;
        settings.batteryDividerBottomOhms = static_cast<float>(number);
    }
    else if (name == "battery.voltage_maximum")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10.0)
            return false;
        settings.batteryVoltageMaximum = static_cast<float>(number);
    }
    else if (name == "battery.voltage_minimum")
    {
        if (!parseNumber(value, number) || number <= 0.0 || number > 10.0)
            return false;
        settings.batteryVoltageMinimum = static_cast<float>(number);
    }
    else
    {
        return true;
    }

    return true;
}

bool writeIntegerLine(Print &file, const char *key, unsigned long value)
{
    return file.print(key) == strlen(key) && file.print('=') == 1 && file.println(value) > 0;
}

bool writeFloatLine(Print &file, const char *key, float value)
{
    return file.print(key) == strlen(key) && file.print('=') == 1 && file.println(value, 3) > 0;
}

} // namespace

const char *SettingsStore::filePath()
{
    return SettingsFilePath;
}

SettingsLoadResult SettingsStore::load(fs::FS &filesystem, Settings &settings) const
{
    if (!filesystem.exists(SettingsFilePath))
    {
        return SettingsLoadResult::NotFound;
    }

    File file = filesystem.open(SettingsFilePath, "r");
    if (!file)
    {
        return SettingsLoadResult::Invalid;
    }

    Settings loaded;
    String section;
    while (file.available())
    {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() == 0 || line[0] == '#' || line[0] == ';')
        {
            continue;
        }

        if (line[0] == '[' && line[line.length() - 1] == ']')
        {
            section = line.substring(1, line.length() - 1);
            section.trim();
            continue;
        }

        const int separator = line.indexOf('=');
        if (separator <= 0)
        {
            file.close();
            return SettingsLoadResult::Invalid;
        }

        String key   = line.substring(0, separator);
        String value = line.substring(separator + 1);
        key.trim();
        value.trim();
        String qualifiedName = section;
        if (qualifiedName.length() > 0)
        {
            qualifiedName += '.';
        }
        qualifiedName += key;

        if (!setValue(loaded, qualifiedName, value))
        {
            file.close();
            return SettingsLoadResult::Invalid;
        }
    }
    file.close();

    if (!loaded.isValid())
    {
        return SettingsLoadResult::Invalid;
    }

    settings = loaded;
    return SettingsLoadResult::Loaded;
}

bool SettingsStore::save(fs::FS &filesystem, const Settings &settings) const
{
    if (!settings.isValid())
    {
        return false;
    }

    File file = filesystem.open(TemporaryFilePath, "w");
    if (!file)
    {
        return false;
    }

    bool written = file.println("[display]") > 0 &&
                   writeIntegerLine(file, "refresh_hz", settings.displayRefreshFrequencyHz) &&
                   writeIntegerLine(file, "contrast", settings.displayContrast) && file.println("[buttons]") > 0 &&
                   writeIntegerLine(file, "debounce_ms", settings.buttonDebounceMs) &&
                   writeIntegerLine(file, "long_click_ms", settings.buttonLongClickMs) &&
                   file.println("[buzzer]") > 0 && writeIntegerLine(file, "frequency_hz", settings.beepFrequencyHz) &&
                   writeIntegerLine(file, "duration_ms", settings.beepDurationMs) && file.println("[battery]") > 0 &&
                   writeFloatLine(file, "divider_top_ohms", settings.batteryDividerTopOhms) &&
                   writeFloatLine(file, "divider_bottom_ohms", settings.batteryDividerBottomOhms) &&
                   writeFloatLine(file, "voltage_maximum", settings.batteryVoltageMaximum) &&
                   writeFloatLine(file, "voltage_minimum", settings.batteryVoltageMinimum);
    file.close();

    if (!written)
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    if (filesystem.exists(SettingsFilePath) && !filesystem.remove(SettingsFilePath))
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    if (!filesystem.rename(TemporaryFilePath, SettingsFilePath))
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    return true;
}

} // namespace SmartCube
