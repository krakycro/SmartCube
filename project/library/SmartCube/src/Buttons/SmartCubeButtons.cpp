#include "SmartCubeButtons.h"

namespace SmartCube
{

ButtonController::ButtonController()
    : _pins{SmartCubeConfig::ButtonLeftPin, SmartCubeConfig::ButtonMiddlePin, SmartCubeConfig::ButtonRightPin},
      _states{}, _clickHandlers{}, _longClickHandlers{}, _pressedLevel(SmartCubeConfig::ButtonPressedLevel),
      _debounceMs(SmartCubeConfig::ButtonDebounceMs), _longClickMs(SmartCubeConfig::ButtonLongClickMs), _begun(false)
{
}

void ButtonController::begin(uint8_t leftPin, uint8_t middlePin, uint8_t rightPin, int inputMode, uint8_t pressedLevel,
                             unsigned long debounceMs, unsigned long longClickMs)
{
    _pins[0]      = leftPin;
    _pins[1]      = middlePin;
    _pins[2]      = rightPin;
    _pressedLevel = pressedLevel;
    _debounceMs   = debounceMs;
    _longClickMs  = longClickMs;

    const unsigned long now = millis();
    for (uint8_t i = 0; i < 3; ++i)
    {
        pinMode(_pins[i], inputMode);
        const bool pressed = readPressed(_pins[i]);
        _states[i]         = {pressed, pressed, false, now, now};
    }
    _begun = true;
}

void ButtonController::setClickHandler(ButtonId button, ButtonCallback callback, void *context)
{
    const uint8_t index   = indexOf(button);
    _clickHandlers[index] = {callback, context};
}

void ButtonController::setLongClickHandler(ButtonId button, ButtonCallback callback, void *context)
{
    const uint8_t index       = indexOf(button);
    _longClickHandlers[index] = {callback, context};
}

void ButtonController::clearHandlers()
{
    for (uint8_t i = 0; i < 3; ++i)
    {
        _clickHandlers[i]     = {nullptr, nullptr};
        _longClickHandlers[i] = {nullptr, nullptr};
    }
}

void ButtonController::update()
{
    if (!_begun)
    {
        return;
    }

    const unsigned long now = millis();
    for (uint8_t i = 0; i < 3; ++i)
    {
        ButtonState &state    = _states[i];
        const bool rawPressed = readPressed(_pins[i]);

        if (rawPressed != state.rawPressed)
        {
            state.rawPressed   = rawPressed;
            state.rawChangedAt = now;
        }

        if (rawPressed != state.stablePressed && now - state.rawChangedAt >= _debounceMs)
        {
            state.stablePressed = rawPressed;
            if (state.stablePressed)
            {
                state.pressedAt      = now;
                state.longClickFired = false;
            }
            else if (!state.longClickFired)
            {
                invoke(_clickHandlers[i], static_cast<ButtonId>(i));
            }
        }

        if (state.stablePressed && !state.longClickFired && _longClickHandlers[i].callback != nullptr &&
            now - state.pressedAt >= _longClickMs)
        {
            state.longClickFired = true;
            invoke(_longClickHandlers[i], static_cast<ButtonId>(i));
        }
    }
}

bool ButtonController::isPressed(ButtonId button) const
{
    return _begun && _states[indexOf(button)].stablePressed;
}

uint8_t ButtonController::indexOf(ButtonId button)
{
    return static_cast<uint8_t>(button);
}

bool ButtonController::readPressed(uint8_t pin) const
{
    return digitalRead(pin) == _pressedLevel;
}

void ButtonController::invoke(const Handler &handler, ButtonId button) const
{
    if (handler.callback != nullptr)
    {
        handler.callback(button, handler.context);
    }
}

} // namespace SmartCube
