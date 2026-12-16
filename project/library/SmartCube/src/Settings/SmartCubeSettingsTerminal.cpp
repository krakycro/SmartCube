#include <LittleFS.h>

#include "../Display/SmartCubeDisplay.h"
#include "../SmartCubeConfig.h"
#include "SmartCubeSettingsStore.h"
#include "SmartCubeSettingsTerminal.h"

namespace SmartCube {

Settings SettingsTerminal::load(Display& display) const {
    Settings settings;
    SettingsStore store;
    showMessage(display, "SmartCube", "Loading settings");
    showMessage(display, "LittleFS", "Mounting...");

    if (!LittleFS.begin()) {
        Serial.println("LittleFS mount failed; using default SmartCube settings");
        showMessage(display, "LittleFS", "Unavailable");
        showSettings(display, settings, "Defaults");
        return settings;
    }

    showMessage(display, "LittleFS", "Mounted");
    showMessage(display, "Settings", "Reading INI...");
    const SettingsLoadResult result = store.load(LittleFS, settings);

    if (result == SettingsLoadResult::Loaded) {
        showMessage(display, "Settings", "INI loaded");
        showSettings(display, settings, "INI loaded");
    } else if (result == SettingsLoadResult::NotFound) {
        if (store.save(LittleFS, settings)) {
            showMessage(display, "Settings", "Defaults saved");
            showSettings(display, settings, "Defaults saved");
        } else {
            Serial.println("Could not write default SmartCube settings");
            showMessage(display, "Settings", "Save failed");
            showSettings(display, settings, "Defaults unsaved");
        }
    } else {
        Serial.println("Invalid SmartCube settings; using defaults");
        showMessage(display, "Settings", "INI invalid");
        showSettings(display, settings, "INI invalid");
    }

    return settings;
}

void SettingsTerminal::save(Display& display, const Settings& settings) const {
    SettingsStore store;
    showMessage(display, "Settings", "Saving...", SmartCubeConfig::SettingsSaveStatusDurationMs);

    const bool saved = LittleFS.begin() && store.save(LittleFS, settings);
    if (saved) {
        showMessage(display, "Settings", "Saved", SmartCubeConfig::SettingsSaveStatusDurationMs);
    } else {
        Serial.println("Could not save SmartCube settings before restart");
        showMessage(display, "Settings", "Save failed",
                    SmartCubeConfig::SettingsSaveStatusDurationMs);
    }

    showMessage(display, "System", "Restarting...", SmartCubeConfig::SettingsSaveStatusDurationMs);
}

void SettingsTerminal::showSettings(Display& display, const Settings& settings,
                                    const char* source) const {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(source);
    display.print("Refresh: ");
    display.print(settings.displayRefreshFrequencyHz);
    display.println("Hz");
    display.print("Contrast: ");
    display.println(settings.displayContrast);
    display.print("Debounce: ");
    display.print(settings.buttonDebounceMs);
    display.println("ms");
    display.print("Long click: ");
    display.print(settings.buttonLongClickMs);
    display.println("ms");
    display.print("Beep: ");
    display.print(settings.beepFrequencyHz);
    display.print("Hz ");
    display.print(settings.beepDurationMs);
    display.println("ms");
    display.print("Div: ");
    display.print(settings.batteryDividerTopOhms / 1000.0f, 1);
    display.print('/');
    display.print(settings.batteryDividerBottomOhms / 1000.0f, 1);
    display.println("k");
    display.print("Batt: ");
    display.print(settings.batteryVoltageMinimum, 1);
    display.print('-');
    display.print(settings.batteryVoltageMaximum, 1);
    display.println('V');
    display.refreshNow();
    delay(SmartCubeConfig::SettingsScreenDurationMs);
}

void SettingsTerminal::showMessage(Display& display, const char* title,
                                   const char* message, unsigned long durationMs) const {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("SmartCube");
    display.println(title);
    display.println(message);
    display.refreshNow();
    delay(durationMs);
}

} // namespace SmartCube
