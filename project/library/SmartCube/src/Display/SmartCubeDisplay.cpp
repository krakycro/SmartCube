#include <Wire.h>

#include "SmartCubeDisplay.h"

namespace SmartCube {

Display::Display()
    : Adafruit_SSD1306(SmartCubeConfig::ScreenWidth, SmartCubeConfig::ScreenHeight, &Wire,
                       SmartCubeConfig::OledResetPin),
      _lastRefreshAt(0),
      _ready(false),
      _refreshed(false) {}

bool Display::begin() {
    _ready = false;
    Wire.begin();
    Wire.setClock(SmartCubeConfig::I2cClockHz);

    bool initialized = false;
    for (uint8_t attempt = 0; attempt < SmartCubeConfig::DisplayBeginAttempts; ++attempt) {
        Wire.beginTransmission(SmartCubeConfig::OledI2cAddress);
        const bool displayFound = Wire.endTransmission() == 0;
        if (displayFound &&
            Adafruit_SSD1306::begin(SSD1306_SWITCHCAPVCC, SmartCubeConfig::OledI2cAddress, true,
                                    false)) {
            initialized = true;
            break;
        }

        if (attempt + 1 < SmartCubeConfig::DisplayBeginAttempts) {
            delay(SmartCubeConfig::DisplayBeginRetryDelayMs);
        }
    }

    if (!initialized) {
        return false;
    }

    setRotation(SmartCubeConfig::OledRotation);
    ssd1306_command(SSD1306_SETCONTRAST);
    ssd1306_command(SmartCubeConfig::OledContrast);
    setTextSize(1);
    setTextColor(SSD1306_WHITE);
    clearDisplay();

    _lastRefreshAt = millis();
    _refreshed = false;
    _ready = true;
    return true;
}

void Display::update() {
    if (!_ready) {
        return;
    }

    const unsigned long now = millis();
    if (!_refreshed || now - _lastRefreshAt >= SmartCubeConfig::DisplayRefreshIntervalMs) {
        refresh(now);
    }
}

void Display::refresh(unsigned long now) {
    Adafruit_SSD1306::display();
    _lastRefreshAt = now;
    _refreshed = true;
}

} // namespace SmartCube
