#include <Esp.h>

#include "../Settings/SmartCubeSettingsTerminal.h"
#include "SmartCubeController.h"

namespace SmartCube
{

void Controller::displayError(const char *message)
{
    _display.clearDisplay();
    _display.setCursor(0, 0);
    _display.println(message);
    _display.display();
    _buzzer.beep(700);
    delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
    _buzzer.beep(700);
    delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
    _buzzer.beep(700);
    delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
}

void Controller::end(const char *message)
{

    _buttons.clearHandlers();
    _display.clearDisplay();
    _display.setCursor(0, 0);
    _display.println(message);
    _display.display();
    _display.clearDisplay();
    _display.display();
    _buzzer.beep(1500);
    delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
    _buzzer.beep(1400);
    delay(SmartCubeConfig::SettingsSaveStatusDurationMs);

    ESP.restart();
}

bool Controller::begin()
{
    return beginWithSettings(Settings{}, true);
}

bool Controller::begin(const Settings &settings)
{
    return beginWithSettings(settings, false);
}

bool Controller::beginWithSettings(const Settings &settings, bool loadFromFilesystem)
{
    _ready = false;
    if (!settings.isValid())
    {
        this->displayError("Invalid settings provided.");
        return false;
    }

    _settings = settings;
    _buzzer.setDefaultBeep(_settings.beepFrequencyHz, _settings.beepDurationMs);
    _buzzer.begin();

    if (loadFromFilesystem)
    {
        _buzzer.beep(1400);
        delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
        _buzzer.beep(1500);
        delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
    }
    else
    {
        _buzzer.beep(500);
        delay(SmartCubeConfig::SettingsSaveStatusDurationMs);
    }

    if (!_display.begin(_settings.displayContrast, _settings.displayColor, _settings.displayRefreshIntervalMs()))
    {
        for (uint8_t beep = 0; beep < SmartCubeConfig::BeginFailureBeepCount; ++beep)
        {
            delay(_settings.beepDurationMs + SmartCubeConfig::BeginFailureBeepPauseMs);
        }

        return false;
    }

    SettingsTerminal settingsTerminal;
    if (loadFromFilesystem)
    {
        _settings = settingsTerminal.load(_display);
    }
    else
    {
        settingsTerminal.showSettings(_display, _settings, "Provided settings");
    }

    _display.setRuntimeConfiguration(_settings.displayContrast, _settings.displayColor,
                                     _settings.displayRefreshIntervalMs());
    _buzzer.setDefaultBeep(_settings.beepFrequencyHz, _settings.beepDurationMs);
    _buttons.begin(SmartCubeConfig::ButtonLeftPin, SmartCubeConfig::ButtonMiddlePin, SmartCubeConfig::ButtonRightPin,
                   SmartCubeConfig::ButtonInputMode, SmartCubeConfig::ButtonPressedLevel,
                   SmartCubeConfig::ButtonDebounceMs, SmartCubeConfig::ButtonLongClickMs);

    _lastFrameAt = millis();
    _ready       = true;

    return true;
}

void Controller::update()
{
    SettingsTerminal settingsTerminal;
    if (settingsTerminal.pollSerialUpload(_display, _settings))
    {
        this->begin(_settings);
    }
    _buttons.update();
    _display.update();
}

bool Controller::run(ConfigRenderer configFrame, InitRenderer initFrame, FrameRenderer renderFrame)
{
    if (!_ready || renderFrame == nullptr)
    {
        this->displayError("Controller not ready or renderFrame is null.");
        return false;
    }

    void *context = configFrame != nullptr ? configFrame() : nullptr;
    if (context == nullptr)
    {
        this->displayError("Failed to create context from configFrame.");
        return false;
    }

    if (initFrame != nullptr)
    {
        const bool initialization = initFrame(*this, context);
        if (!initialization)
        {
            this->displayError("Initialization failed in initFrame.");
            return false;
        }
        _display.update();
    }

    while (true)
    {
        SettingsTerminal settingsTerminal;
        if (settingsTerminal.pollSerialUpload(_display, _settings))
        {
            _buzzer.beep(700);
            this->begin(_settings);
        }
        _buttons.update();
        const unsigned long now = millis();
        if (now - _lastFrameAt >= _settings.displayRefreshIntervalMs())
        {
            _display.clearDisplay();
            const bool keepRunning = renderFrame(*this, context);
            _display.update();
            _lastFrameAt = millis();
            if (!keepRunning)
            {
                this->end("Shutting down...");
                return true;
            }
        }
        delay(SmartCubeConfig::DisplayPollIntervalMs);
    }

    return true;
}

Display &Controller::display()
{
    return _display;
}

ButtonController &Controller::buttons()
{
    return _buttons;
}

Buzzer &Controller::buzzer()
{
    return _buzzer;
}

const Settings &Controller::settings() const
{
    return _settings;
}

} // namespace SmartCube
