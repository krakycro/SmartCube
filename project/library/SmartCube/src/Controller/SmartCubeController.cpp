#include "SmartCubeController.h"

namespace SmartCube {

bool Controller::begin() {
    _ready = false;
    _buzzer.begin();
    _buttons.begin();

    if (!_display.begin()) {
        for (uint8_t beep = 0; beep < SmartCubeConfig::BeginFailureBeepCount; ++beep) {
            _buzzer.beep();
            delay(SmartCubeConfig::BeepDurationMs + SmartCubeConfig::BeginFailureBeepPauseMs);
        }
        return false;
    }

    _lastFrameAt = millis();
    _ready = true;
    return true;
}

void Controller::update() {
    _buttons.update();
    _display.update();
}

bool Controller::run(FrameRenderer renderFrame) {
    if (!_ready || renderFrame == nullptr) {
        return false;
    }

    while (true) {
        _buttons.update();
        const unsigned long now = millis();
        if (now - _lastFrameAt >= SmartCubeConfig::DisplayRefreshIntervalMs) {
            const bool keepRunning = renderFrame(*this);
            _display.update();
            _lastFrameAt = millis();
            if (!keepRunning) {
                return true;
            }
        }
        delay(SmartCubeConfig::DisplayPollIntervalMs);
    }
}

Display& Controller::display() {
    return _display;
}

ButtonController& Controller::buttons() {
    return _buttons;
}

Buzzer& Controller::buzzer() {
    return _buzzer;
}

} // namespace SmartCube
