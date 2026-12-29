#include <Wire.h>

#include <cstring>

#include "SmartCubeDisplay.h"

namespace SmartCube
{

Display::Display()
    : Adafruit_SSD1306(SmartCubeConfig::ScreenWidth, SmartCubeConfig::ScreenHeight, &Wire,
                       SmartCubeConfig::OledResetPin),
      _lastRefreshAt(0),
      _refreshIntervalMs(1000UL / SmartCubeConfig::DisplayRefreshFrequencyHz),
      _toastStartedAt(0),
      _toastDurationMs(0),
      _toastTextX(0),
      _toastTextY(0),
      _toastTextWidth(0),
      _toastTextHeight(0),
      _toastText{},
      _ready(false),
      _refreshed(false),
      _toastActive(false)
{
}

bool Display::begin(const Settings &settings)
{
    _ready             = false;
    _refreshIntervalMs = settings.displayRefreshIntervalMs();
    _toastActive       = false;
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
    ssd1306_command(settings.displayContrast);
    setTextSize(1);
    setTextColor(SSD1306_WHITE);
    // setTextColor(settings.displayColor);
    clearDisplay();

    _lastRefreshAt = millis();
    _refreshed     = false;
    _ready         = true;
    return true;
}

void Display::setRuntimeConfiguration(const Settings &settings)
{
    _refreshIntervalMs = 1000UL / settings.displayRefreshFrequencyHz;
    if (_ready)
    {
        ssd1306_command(SSD1306_SETCONTRAST);
        ssd1306_command(settings.displayContrast);
        setTextColor(SSD1306_WHITE);
        // setTextColor(settings.displayColor);
    }
}

bool Display::showToast(const char *text, unsigned long durationMs)
{
    if (!_ready || text == nullptr || text[0] == '\0' || durationMs == 0)
    {
        return false;
    }

    const size_t textLength = std::strlen(text);
    if (textLength >= sizeof(_toastText))
    {
        return false;
    }

    GFXfont *const previousFont        = getFont();
    const uint8_t previousTextSizeX    = getTextSizeX();
    const uint8_t previousTextSizeY    = getTextSizeY();
    const uint16_t previousTextColor   = getTextColor();
    const uint16_t previousTextBgColor = getTextBgColor();
    const int16_t previousCursorX      = getCursorX();
    const int16_t previousCursorY      = getCursorY();

    setFont(SmartCubeConfig::ToastFont);
    setTextSize(SmartCubeConfig::ToastSize);
    int16_t textOffsetX = 0;
    int16_t textOffsetY = 0;
    uint16_t textWidth  = 0;
    uint16_t textHeight = 0;
    getTextBounds(text, 0, 0, &textOffsetX, &textOffsetY, &textWidth, &textHeight);

    setFont(previousFont);
    setTextSize(previousTextSizeX, previousTextSizeY);
    setTextColor(previousTextColor, previousTextBgColor);
    setCursor(previousCursorX, previousCursorY);

    const int16_t maxTextWidth  = SmartCubeConfig::ScreenWidth
                                  - 2 * (SmartCubeConfig::ToastHorizontalPadding + SmartCubeConfig::ToastScreenMargin);
    const int16_t maxTextHeight = SmartCubeConfig::ScreenHeight
                                  - 2 * (SmartCubeConfig::ToastVerticalPadding + SmartCubeConfig::ToastScreenMargin);
    if (textWidth == 0 || textHeight == 0 || textWidth > maxTextWidth || textHeight > maxTextHeight)
    {
        return false;
    }

    std::memcpy(_toastText, text, textLength + 1);
    _toastTextX      = textOffsetX;
    _toastTextY      = textOffsetY;
    _toastTextWidth  = textWidth;
    _toastTextHeight = textHeight;
    _toastStartedAt  = millis();
    _toastDurationMs = durationMs;
    _toastActive     = true;
    return true;
}

void Display::clearToast()
{
    _toastActive  = false;
    _toastText[0] = '\0';
}

void Display::refreshNow()
{
    if (_ready)
    {
        refresh(millis());
    }
}

void Display::update(const Settings &settings)
{
    if (!_ready)
    {
        return;
    }

    const unsigned long now = millis();
    drawToast(settings, now);
    if (!_refreshed || now - _lastRefreshAt >= _refreshIntervalMs)
    {
        refresh(now);
    }
}

void Display::drawToast(const Settings &settings, unsigned long now)
{
    if (!_toastActive)
    {
        return;
    }
    if (now - _toastStartedAt >= _toastDurationMs)
    {
        _toastActive = false;
        return;
    }

    const int16_t boxWidth  = _toastTextWidth + 2 * SmartCubeConfig::ToastHorizontalPadding;
    const int16_t boxHeight = _toastTextHeight + 2 * SmartCubeConfig::ToastVerticalPadding;
    const int16_t boxX      = (SmartCubeConfig::ScreenWidth - boxWidth) / 2;
    int16_t boxY            = (SmartCubeConfig::ScreenHeight - boxHeight) / 2 - SmartCubeConfig::ToastVerticalOffset;
    if (boxY < SmartCubeConfig::ToastScreenMargin)
    {
        boxY = SmartCubeConfig::ToastScreenMargin;
    }

    fillRoundRect(boxX, boxY, boxWidth, boxHeight, 5,
                  (settings.toastColorInverted ? SmartCubeConfig::ToastColor : SmartCubeConfig::ToastBgColor));
    drawRoundRect(boxX, boxY, boxWidth, boxHeight, 5,
                  (settings.toastColorInverted ? SmartCubeConfig::ToastBgColor : SmartCubeConfig::ToastColor));

    GFXfont *const previousFont        = getFont();
    const uint8_t previousTextSizeX    = getTextSizeX();
    const uint8_t previousTextSizeY    = getTextSizeY();
    const uint16_t previousTextColor   = getTextColor();
    const uint16_t previousTextBgColor = getTextBgColor();
    const int16_t previousCursorX      = getCursorX();
    const int16_t previousCursorY      = getCursorY();

    setFont(SmartCubeConfig::ToastFont);
    setTextSize(SmartCubeConfig::ToastSize);
    setTextColor((settings.toastColorInverted ? SmartCubeConfig::ToastBgColor : SmartCubeConfig::ToastColor));
    setCursor(boxX + (boxWidth - _toastTextWidth) / 2 - _toastTextX,
              boxY + (boxHeight - _toastTextHeight) / 2 - _toastTextY);
    print(_toastText);

    setFont(previousFont);
    setTextSize(previousTextSizeX, previousTextSizeY);
    setTextColor(previousTextColor, previousTextBgColor);
    setCursor(previousCursorX, previousCursorY);
}

void Display::refresh(unsigned long now)
{
    Adafruit_SSD1306::display();
    _lastRefreshAt = now;
    _refreshed     = true;
}

bool Display::drawText(uint8_t x, uint8_t y, const char *text, bool inverted, TextAlign align)
{
    if (!_ready || text == nullptr || text[0] == '\0')
    {
        return false;
    }

    GFXfont *const previousFont        = getFont();
    const uint8_t previousTextSizeX    = getTextSizeX();
    const uint8_t previousTextSizeY    = getTextSizeY();
    const uint16_t previousTextColor   = getTextColor();
    const uint16_t previousTextBgColor = getTextBgColor();
    const int16_t previousCursorX      = getCursorX();
    const int16_t previousCursorY      = getCursorY();

    setFont(SmartCubeConfig::TextFont);
    setTextSize(SmartCubeConfig::TextSize);
    int16_t textOffsetX = 0;
    int16_t textOffsetY = 0;
    uint16_t textWidth  = 0;
    uint16_t textHeight = 0;
    getTextBounds(text, 0, 0, &textOffsetX, &textOffsetY, &textWidth, &textHeight);

    if (textWidth == 0
        || textHeight == 0
        || textWidth > SmartCubeConfig::ScreenWidth
        || textHeight > SmartCubeConfig::ScreenHeight)
    {
        return false;
    }

    const int16_t textX =
        align == TextAlign::Right ? static_cast<int16_t>(x) - textWidth - textOffsetX : static_cast<int16_t>(x);
    const int16_t fillX = textX + textOffsetX;

    if (inverted)
    {
        fillRect(fillX, y + textOffsetY, textWidth, textHeight, SmartCubeConfig::TextColor);
        setTextColor(SmartCubeConfig::TextBgColor);
    }
    else
    {
        setTextColor(SmartCubeConfig::TextColor);
    }
    setCursor(textX, y);
    print(text);

    setFont(previousFont);
    setTextSize(previousTextSizeX, previousTextSizeY);
    setTextColor(previousTextColor, previousTextBgColor);
    setCursor(previousCursorX, previousCursorY);

    return true;
}

bool Display::drawIcon(uint8_t x, uint8_t y, const bool (&pixels)[10][10], bool inverted)
{
    if (!_ready)
    {
        return false;
    }

    const int16_t iconRight  = static_cast<int16_t>(x) + 9;
    const int16_t iconBottom = static_cast<int16_t>(y) + 9;
    if (iconRight >= SmartCubeConfig::ScreenWidth || iconBottom >= SmartCubeConfig::ScreenHeight)
    {
        return false;
    }

    for (uint8_t row = 0; row < 10; ++row)
    {
        for (uint8_t column = 0; column < 10; ++column)
        {
            const bool corner  = (row == 0 || row == 9) && (column == 0 || column == 9);
            const bool pixelOn = corner && inverted ? false : pixels[row][column] ^ inverted;
            if (pixelOn)
            {
                drawPixel(x + column, y + row, SmartCubeConfig::TextColor);
            }
            else
            {
                drawPixel(x + column, y + row, SmartCubeConfig::TextBgColor);
            }
        }
    }

    return true;
}

} // namespace SmartCube
