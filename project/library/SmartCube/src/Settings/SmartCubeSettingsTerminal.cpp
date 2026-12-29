#include <LittleFS.h>
#include <stdlib.h>
#include <string.h>

#include "../Display/SmartCubeDisplay.h"
#include "../SmartCubeConfig.h"
#include "SmartCubeSettingsStore.h"
#include "SmartCubeSettingsTerminal.h"

namespace SmartCube
{

Settings SettingsTerminal::load(Display &display) const
{
    Settings settings;
    SettingsStore store;
    showMessage(display, "SmartCube", "Loading settings");
    showMessage(display, "LittleFS", "Mounting...");

    if (!LittleFS.begin())
    {
        Serial.println("LittleFS mount failed; using default SmartCube settings");
        showMessage(display, "LittleFS", "Unavailable");
        showSettings(display, settings, "Defaults");
        return settings;
    }

    showMessage(display, "LittleFS", "Mounted");
    showMessage(display, "Settings", "Reading INI...");
    const SettingsLoadResult result = store.load(LittleFS, settings);

    if (result == SettingsLoadResult::Loaded)
    {
        showMessage(display, "Settings", "INI loaded");
        showSettings(display, settings, "INI loaded");
    }
    else if (result == SettingsLoadResult::NotFound)
    {
        if (store.save(LittleFS, settings))
        {
            showMessage(display, "Settings", "Defaults saved");
            showSettings(display, settings, "Defaults saved");
        }
        else
        {
            Serial.println("Could not write default SmartCube settings");
            showMessage(display, "Settings", "Save failed");
            showSettings(display, settings, "Defaults unsaved");
        }
    }
    else
    {
        Serial.println("Invalid SmartCube settings; using defaults");
        showMessage(display, "Settings", "INI invalid");
        showSettings(display, settings, "INI invalid");
    }

    return settings;
}

void SettingsTerminal::save(Display &display, const Settings &settings) const
{
    SettingsStore store;
    showMessage(display, "Settings", "Saving...", SmartCubeConfig::SettingsSaveStatusDurationMs);

    const bool saved = LittleFS.begin() && store.save(LittleFS, settings);
    if (saved)
    {
        showMessage(display, "Settings", "Saved", SmartCubeConfig::SettingsSaveStatusDurationMs);
    }
    else
    {
        Serial.println("Could not save SmartCube settings before restart");
        showMessage(display, "Settings", "Save failed", SmartCubeConfig::SettingsSaveStatusDurationMs);
    }
}

bool SettingsTerminal::pollSerialUpload(Display &display, Settings &settings) const
{
    static char command[40];
    static size_t commandLength = 0;
    static bool commandOverflow = false;

    while (Serial.available())
    {
        const int incoming = Serial.read();
        if (incoming == '\r')
        {
            continue;
        }
        if (incoming == '\n')
        {
            if (commandOverflow)
            {
                commandLength   = 0;
                commandOverflow = false;
                continue;
            }

            command[commandLength]     = '\0';
            const bool isUploadCommand = strncmp(command, "SCFG/1 ", 7) == 0;
            char *end                  = nullptr;
            const unsigned long size   = isUploadCommand ? strtoul(command + 7, &end, 10) : 0;
            const bool validSize       = isUploadCommand
                                         && end != command + 7
                                         && *end == '\0'
                                         && size > 0
                                         && size <= SmartCubeConfig::SerialSettingsUploadMaxBytes;
            commandLength              = 0;

            if (!isUploadCommand)
            {
                continue;
            }
            if (!validSize)
            {
                Serial.println("SCFG ERROR size");
                showMessage(display, "Serial upload", "Invalid size");
                return false;
            }
            if (!LittleFS.begin())
            {
                Serial.println("SCFG ERROR filesystem");
                showMessage(display, "Serial upload", "FS unavailable");
                return false;
            }

            showMessage(display, "Serial upload", "Receiving...");
            Serial.println("SCFG READY");
            Serial.flush();

            SettingsStore store;
            if (!store.receive(LittleFS, Serial, size, settings))
            {
                Serial.println("SCFG ERROR settings");
                showMessage(display, "Serial upload", "Rejected");
                return false;
            }

            Serial.println("SCFG OK");
            Serial.flush();
            showMessage(display, "Serial upload", "Saved");
            return true;
        }

        if (!commandOverflow && commandLength < sizeof(command) - 1)
        {
            command[commandLength++] = static_cast<char>(incoming);
        }
        else
        {
            commandOverflow = true;
        }
    }

    return false;
}

void SettingsTerminal::showSettings(Display &display, const Settings &settings, const char *source) const
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(source);
    settings.print(display);
    display.refreshNow();
    delay(SmartCubeConfig::SettingsScreenDurationMs);
}

void SettingsTerminal::showMessage(Display &display, const char *title, const char *message,
                                   unsigned long durationMs) const
{
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("SmartCube");
    display.println(title);
    display.println(message);
    display.refreshNow();
    delay(durationMs);
}

} // namespace SmartCube
