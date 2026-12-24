#pragma once

#include <Arduino.h>

#include "../Settings/SmartCubeSettings.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

enum class ButtonId : uint8_t
{
    Left,
    Middle,
    Right
};

using ButtonCallback = void (*)(ButtonId button, void *context);

class ButtonController
{
  public:
    ButtonController();

    void begin(uint8_t leftPin = SmartCubeConfig::ButtonLeftPin, uint8_t middlePin = SmartCubeConfig::ButtonMiddlePin,
               uint8_t rightPin = SmartCubeConfig::ButtonRightPin, int inputMode = SmartCubeConfig::ButtonInputMode,
               uint8_t pressedLevel      = SmartCubeConfig::ButtonPressedLevel,
               unsigned long debounceMs  = SmartCubeConfig::ButtonDebounceMs,
               unsigned long holdingMs   = SmartCubeConfig::ButtonHoldHandlerMs,
               unsigned long longClickMs = SmartCubeConfig::ButtonLongClickMs);

    void setPressHandler(ButtonId button, ButtonCallback callback, void *context = nullptr);
    void setClickHandler(ButtonId button, ButtonCallback callback, void *context = nullptr);
    void setHoldHandler(ButtonId button, ButtonCallback callback, void *context = nullptr);
    void setLongClickHandler(ButtonId button, ButtonCallback callback, void *context = nullptr);
    void clearHandlers();
    void update();
    bool isPressed(ButtonId button) const;

  private:
    struct ButtonState
    {
        bool rawPressed;
        bool stablePressed;
        bool holdFired;
        bool longClickFired;
        unsigned long rawChangedAt;
        unsigned long pressedAt;
    };

    struct Handler
    {
        ButtonCallback callback;
        void *context;
    };

    static uint8_t indexOf(ButtonId button);
    bool readPressed(uint8_t pin) const;
    void invoke(const Handler &handler, ButtonId button) const;

    uint8_t _pins[3];
    ButtonState _states[3];
    Handler _pressHandlers[3];
    Handler _clickHandlers[3];
    Handler _holdHandlers[3];
    Handler _longClickHandlers[3];
    uint8_t _pressedLevel;
    unsigned long _debounceMs;
    unsigned long _holdingMs;
    unsigned long _longClickMs;
    bool _begun;
};

} // namespace SmartCube
