#include <Esp.h>

#include "../Settings/SmartCubePersistentDataStore.h"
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
    _buzzer.setDefaultBeep(_settings);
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

    if (!_display.begin(_settings))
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

    PersistentData persistentData;
    PersistentDataStore persistentDataStore;
    if (persistentDataStore.load(persistentData))
    {
        _settings.beepMuted = persistentData.beepMuted;
    }

    _display.setRuntimeConfiguration(_settings);
    _buzzer.setDefaultBeep(_settings);
    _buttons.begin(SmartCubeConfig::ButtonLeftPin, SmartCubeConfig::ButtonMiddlePin, SmartCubeConfig::ButtonRightPin,
                   SmartCubeConfig::ButtonInputMode, SmartCubeConfig::ButtonPressedLevel,
                   SmartCubeConfig::ButtonDebounceMs, SmartCubeConfig::ButtonHoldHandlerMs,
                   SmartCubeConfig::ButtonLongClickMs);

    _lastFrameAt = millis();
    _ready       = true;

    return true;
}

// void Controller::update()
// {
//     SettingsTerminal settingsTerminal;
//     if (settingsTerminal.pollSerialUpload(_display, _settings))
//     {
//         this->begin(_settings);
//     }
//     _display.update(_settings);
//     _buttons.update();
// }

bool Controller::run(ConfigRenderer configFrame, InitRenderer initFrame, FrameRenderer renderFrame)
{
    if (!_ready || renderFrame == nullptr)
    {
        this->displayError("Controller not ready or renderFrame is null.");
        return false;
    }

    void *context = configFrame != nullptr ? configFrame(*this) : nullptr;
    if (context == nullptr)
    {
        this->displayError("Failed to create context from configFrame.");
        return false;
    }

    if (initFrame != nullptr)
    {
        _buttons.clearHandlers();
        const bool initialization = initFrame(*this, context);
        if (!initialization)
        {
            this->displayError("Initialization failed in initFrame.");
            return false;
        }
        _display.update(this->_settings);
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
            status.active = renderFrame(*this, context);
            _buttons.update();
            _display.update(_settings);
            _lastFrameAt = millis();
            if (status.active != status.previous)
            {
                // this->end("Shutting down...");
                status.previous = status.active;
                break; // return true;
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

bool Controller::registerChannel(ControlCHannels ch, uint8_t id)
{
    if (_channelData[ch] != 0)
    {
        return false;
    }

    _channelData[ch] = id;

    return true;
}

ControlCHannels Controller::getChannelStatus()
{
    return status.active;
}

} // namespace SmartCube
