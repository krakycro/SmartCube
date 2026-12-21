#include <Wire.h>

#include "SmartCubeDisplay.h"

namespace SmartCube
{

Display::Display()
    : Adafruit_SSD1306(SmartCubeConfig::ScreenWidth, SmartCubeConfig::ScreenHeight, &Wire,
                       SmartCubeConfig::OledResetPin),
      _lastRefreshAt(0), _refreshIntervalMs(1000UL / SmartCubeConfig::DisplayRefreshFrequencyHz), _ready(false),
      _refreshed(false)
{
}

bool Display::begin(uint8_t contrast, uint8_t color, unsigned long refreshIntervalMs)
{
    _ready             = false;
    _refreshIntervalMs = refreshIntervalMs;
    Wire.begin();
    Wire.setClock(SmartCubeConfig::I2cClockHz);

    bool initialized = false;
    for (uint8_t attempt = 0; attempt < SmartCubeConfig::DisplayBeginAttempts; ++attempt)
    {
        Wire.beginTransmission(SmartCubeConfig::OledI2cAddress);
        const bool displayFound = Wire.endTransmission() == 0;
        if (displayFound && Adafruit_SSD1306::begin(SSD1306_SWITCHCAPVCC, SmartCubeConfig::OledI2cAddress, true, false))
        {
            initialized = true;
            break;
        }

        if (attempt + 1 < SmartCubeConfig::DisplayBeginAttempts)
        {
            delay(SmartCubeConfig::DisplayBeginRetryDelayMs);
        }
    }

    if (!initialized)
    {
        return false;
    }

    setRotation(SmartCubeConfig::OledRotation);
    ssd1306_command(SSD1306_SETCONTRAST);
    ssd1306_command(contrast);
    setTextSize(1);
    setTextColor(SSD1306_WHITE);
    setTextColor(color);
    clearDisplay();

    _lastRefreshAt = millis();
    _refreshed     = false;
    _ready         = true;
    return true;
}

void Display::setRuntimeConfiguration(uint8_t contrast, uint8_t color, unsigned long refreshIntervalMs)
{
    _refreshIntervalMs = refreshIntervalMs;
    if (_ready)
    {
        ssd1306_command(SSD1306_SETCONTRAST);
        ssd1306_command(contrast);
        setTextColor(SSD1306_WHITE);
        setTextColor(color);
    }
}

void Display::refreshNow()
{
    if (_ready)
    {
        refresh(millis());
    }
}

void Display::update()
{
    if (!_ready)
    {
        return;
    }

    const unsigned long now = millis();
    if (!_refreshed || now - _lastRefreshAt >= _refreshIntervalMs)
    {
        refresh(now);
    }
}

void Display::refresh(unsigned long now)
{
    Adafruit_SSD1306::display();
    _lastRefreshAt = now;
    _refreshed     = true;
}

} // namespace SmartCube
