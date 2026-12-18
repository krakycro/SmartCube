#include <Esp.h>

#include "../Settings/SmartCubeSettingsTerminal.h"
#include "SmartCubeController.h"

namespace SmartCube
{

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
        return false;
    }

    _settings = settings;
    _buzzer.setDefaultBeep(_settings.beepFrequencyHz, _settings.beepDurationMs);
    _buzzer.begin();

    if (!_display.begin(_settings.displayContrast, _settings.displayRefreshIntervalMs()))
    {
        for (uint8_t beep = 0; beep < SmartCubeConfig::BeginFailureBeepCount; ++beep)
        {
            _buzzer.beep();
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

    _display.setRuntimeConfiguration(_settings.displayContrast, _settings.displayRefreshIntervalMs());
    _buzzer.setDefaultBeep(_settings.beepFrequencyHz, _settings.beepDurationMs);
    _buttons.begin(SmartCubeConfig::ButtonLeftPin, SmartCubeConfig::ButtonMiddlePin, SmartCubeConfig::ButtonRightPin,
                   SmartCubeConfig::ButtonInputMode, SmartCubeConfig::ButtonPressedLevel, _settings.buttonDebounceMs,
                   _settings.buttonLongClickMs);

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

bool Controller::run(FrameRenderer renderFrame)
{
    if (!_ready || renderFrame == nullptr)
    {
        return false;
    }

    while (true)
    {
        SettingsTerminal settingsTerminal;
        if (settingsTerminal.pollSerialUpload(_display, _settings))
        {
            this->begin(_settings);
        }
        _buttons.update();
        const unsigned long now = millis();
        if (now - _lastFrameAt >= _settings.displayRefreshIntervalMs())
        {
            const bool keepRunning = renderFrame(*this);
            _display.update();
            _lastFrameAt = millis();
            if (!keepRunning)
            {
                // SettingsTerminal settingsTerminal;
                // settingsTerminal.save(_display, _settings);
                ESP.restart();
                return true;
            }
        }
        delay(SmartCubeConfig::DisplayPollIntervalMs);
    }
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
