#pragma once

#include "../Buttons/SmartCubeButtons.h"
#include "../Buzzer/SmartCubeBuzzer.h"
#include "../Display/SmartCubeDisplay.h"
#include "../Settings/SmartCubeSettings.h"

namespace SmartCube
{

class Controller
{
  public:
    using FrameRenderer  = bool (*)(Controller &controller, void *context);
    using InitRenderer   = bool (*)(Controller &controller, void *context);
    using ConfigRenderer = void *(*)();

    bool begin();
    bool begin(const Settings &settings);
    void update();
    bool run(ConfigRenderer configFrame, InitRenderer initFrame, FrameRenderer renderFrame);

    Display &display();
    ButtonController &buttons();
    Buzzer &buzzer();
    const Settings &settings() const;

  private:
    bool beginWithSettings(const Settings &settings, bool loadFromFilesystem);
    void displayError(const char *message);
    void end(const char *message);

    Display _display;
    ButtonController _buttons;
    Buzzer _buzzer;
    Settings _settings;
    unsigned long _lastFrameAt = 0;
    bool _ready                = false;
};

} // namespace SmartCube
