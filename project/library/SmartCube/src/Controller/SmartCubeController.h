#pragma once

#include "../Buttons/SmartCubeButtons.h"
#include "../Buzzer/SmartCubeBuzzer.h"
#include "../Display/SmartCubeDisplay.h"

namespace SmartCube {

class Controller {
  public:
    using FrameRenderer = bool (*)(Controller& controller);

    bool begin();
    void update();
    bool run(FrameRenderer renderFrame);

    Display& display();
    ButtonController& buttons();
    Buzzer& buzzer();

  private:
    Display _display;
    ButtonController _buttons;
    Buzzer _buzzer;
    unsigned long _lastFrameAt = 0;
    bool _ready = false;
};

} // namespace SmartCube
