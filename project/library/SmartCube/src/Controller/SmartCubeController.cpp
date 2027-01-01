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
    delay(SmartCubeConfig::BeginFailureBeepDurationMs);
    _buzzer.beep(700);
    delay(SmartCubeConfig::BeginFailureBeepDurationMs);
    _buzzer.beep(700);
    delay(SmartCubeConfig::BeginFailureBeepDurationMs);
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
            _buzzer.beep(SmartCubeConfig::BeginFailureBeepFrequencyHz, SmartCubeConfig::BeginFailureBeepDurationMs);
            delay(SmartCubeConfig::BeginFailureBeepDurationMs);
            delay(SmartCubeConfig::BeginFailureBeepPauseMs);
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
        _settings.perBeepMuted       = persistentData.beepMuted;
        _settings.perDisplayContrast = persistentData.brightness;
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
        if (_buzzerQueueCount > 0 && now >= _nextBuzzerAt)
        {
            const BuzzerPacket &packet = _buzzerQueue[_buzzerQueueHead];
            _buzzer.beep(packet.frequencyHz,
                         SmartCubeConfig::BuzzerPacketDurationMs + SmartCubeConfig::BuzzerPacketOverlapMs);
            _buzzerQueueHead = (_buzzerQueueHead + 1) % SmartCubeConfig::BuzzerQueueSize;
            --_buzzerQueueCount;
            _nextBuzzerAt = now + SmartCubeConfig::BuzzerPacketDurationMs;
        }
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

bool Controller::beep(const BuzzerPacket *packets, uint8_t packetCount)
{
    if (packets == nullptr || packetCount == 0 || _buzzerQueueCount >= SmartCubeConfig::BuzzerQueueThreshold)
    {
        return false;
    }

    uint16_t expandedPacketCount = 0;
    for (uint8_t i = 0; i < packetCount; ++i)
    {
        if (packets[i].durationMs == 0)
        {
            continue;
        }
        expandedPacketCount +=
            static_cast<uint16_t>((packets[i].durationMs + SmartCubeConfig::BuzzerPacketDurationMs - 1)
                                  / SmartCubeConfig::BuzzerPacketDurationMs);
    }

    if (expandedPacketCount == 0 || expandedPacketCount > SmartCubeConfig::BuzzerQueueSize - _buzzerQueueCount)
    {
        return false;
    }

    for (uint8_t i = 0; i < packetCount; ++i)
    {
        unsigned long remainingMs = packets[i].durationMs;
        while (remainingMs > 0)
        {
            const unsigned long chunkDurationMs = remainingMs > SmartCubeConfig::BuzzerPacketDurationMs
                                                      ? SmartCubeConfig::BuzzerPacketDurationMs
                                                      : remainingMs;
            const uint8_t tail = (_buzzerQueueHead + _buzzerQueueCount) % SmartCubeConfig::BuzzerQueueSize;
            _buzzerQueue[tail] = {packets[i].frequencyHz, chunkDurationMs};
            ++_buzzerQueueCount;
            remainingMs -= chunkDurationMs;
        }
    }
    return true;
}

bool Controller::beep(unsigned int frequencyHz)
{
    BuzzerPacket packet{frequencyHz, _buzzer.defaultDurationMs()};
    return this->beep(&packet, 1);
}

bool Controller::beep()
{
    return this->beep(_buzzer.defaultFrequencyHz());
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

Settings &Controller::settings()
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
