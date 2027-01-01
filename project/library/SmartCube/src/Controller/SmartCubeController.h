#pragma once

#include "../Buttons/SmartCubeButtons.h"
#include "../Buzzer/SmartCubeBuzzer.h"
#include "../Display/SmartCubeDisplay.h"
#include "../Settings/SmartCubeSettings.h"

namespace SmartCube
{

enum ControlCHannels
{
    CH_INIT = 0,
    CH_MAIN,
    CH_MENU,
    CH_EDIT,
    CH_01,
    CH_02,
    CH_03,
    CH_04,
    CH_05,
    CH_06,
    CH_07,
    CH_08,
    CH_OFF,
    CH_MAX
};

struct ControllStatus
{
    ControlCHannels active;
    ControlCHannels previous;
};

class Controller
{
  public:
    using FrameRenderer  = SmartCube::ControlCHannels (*)(Controller &controller, void *context);
    using InitRenderer   = bool (*)(Controller &controller, void *context);
    using ConfigRenderer = void *(*)(SmartCube::Controller &controller);

    bool begin();
    bool begin(const Settings &settings);
    void update();
    bool run(ConfigRenderer configFrame, InitRenderer initFrame, FrameRenderer renderFrame);

    Display &display();
    ButtonController &buttons();
    Buzzer &buzzer();
    Settings &settings();

    bool registerChannel(ControlCHannels ch, uint8_t id);
    ControlCHannels getChannelStatus();
    bool beep(const BuzzerPacket *packets, uint8_t packetCount);
    bool beep(unsigned int frequencyHz);
    bool beep();

  private:
    bool beginWithSettings(const Settings &settings, bool loadFromFilesystem);
    void displayError(const char *message);
    void end(const char *message);

    ControllStatus status;
    uint8_t _channelData[ControlCHannels::CH_MAX];
    Display _display;
    ButtonController _buttons;
    Buzzer _buzzer;
    BuzzerPacket _buzzerQueue[SmartCubeConfig::BuzzerQueueSize];
    uint8_t _buzzerQueueCount   = 0;
    uint8_t _buzzerQueueHead    = 0;
    unsigned long _nextBuzzerAt = 0;
    Settings _settings;
    unsigned long _lastFrameAt = 0;
    bool _ready                = false;
};

} // namespace SmartCube
