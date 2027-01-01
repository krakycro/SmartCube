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
      _configuredContrast(0),
      _toastStartedAt(0),
      _toastDurationMs(0),
      _toastTextX(0),
      _toastTextY(0),
      _toastTextWidth(0),
      _toastTextHeight(0),
      _toastText{},
      _toastLineCount(0),
      _toastLineOffsetsX{},
      _toastLineOffsetsY{},
      _toastLineWidths{},
      _toastLineHeights{},
      _toastAlign(TextAlign::Center),
      _toastPosition(ToastPosition::Center),
      _ready(false),
      _refreshed(false),
      _toastActive(false)
{
}

bool Display::begin(const Settings &settings)
{
    _ready              = false;
    _refreshIntervalMs  = settings.displayRefreshIntervalMs();
    _configuredContrast = settings.perDisplayContrast;
    _toastActive        = false;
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
    ssd1306_command(_configuredContrast);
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
    _refreshIntervalMs  = 1000UL / settings.displayRefreshFrequencyHz;
    _configuredContrast = settings.perDisplayContrast;
    if (_ready)
    {
        ssd1306_command(SSD1306_SETCONTRAST);
        ssd1306_command(_configuredContrast);
        setTextColor(SSD1306_WHITE);
        // setTextColor(settings.displayColor);
    }
}

void Display::setContrast(uint8_t contrast)
{
    if (_ready)
    {
        ssd1306_command(SSD1306_SETCONTRAST);
        ssd1306_command(contrast);
    }
}

bool Display::showToast(const char *text, unsigned long durationMs)
{
    if (!_ready || text == nullptr || text[0] == '\0')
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
    _toastLineCount       = 1;
    _toastLineOffsetsX[0] = textOffsetX;
    _toastLineOffsetsY[0] = textOffsetY;
    _toastLineWidths[0]   = textWidth;
    _toastLineHeights[0]  = textHeight;
    _toastTextX           = textOffsetX;
    _toastTextY           = textOffsetY;
    _toastTextWidth       = textWidth;
    _toastTextHeight      = textHeight;
    _toastStartedAt       = millis();
    _toastDurationMs      = durationMs;
    _toastActive          = true;
    return true;
}

bool Display::showToast(const char *const *lines, uint8_t lineCount, TextAlign align, ToastPosition position,
                        unsigned long durationMs)
{
    if (lines == nullptr || lineCount == 0 || lineCount > 4)
    {
        return false;
    }

    size_t joinedLength = 0;
    for (uint8_t i = 0; i < lineCount; ++i)
    {
        if (lines[i] == nullptr || lines[i][0] == '\0')
        {
            return false;
        }
        joinedLength += std::strlen(lines[i]);
        if (i > 0)
        {
            ++joinedLength;
        }
    }
    if (joinedLength >= sizeof(_toastText))
    {
        return false;
    }

    char *destination = _toastText;
    for (uint8_t i = 0; i < lineCount; ++i)
    {
        if (i > 0)
        {
            *destination++ = '\n';
        }
        const size_t lineLength = std::strlen(lines[i]);
        std::memcpy(destination, lines[i], lineLength);
        destination += lineLength;
    }
    *destination = '\0';

    GFXfont *const previousFont        = getFont();
    const uint8_t previousTextSizeX    = getTextSizeX();
    const uint8_t previousTextSizeY    = getTextSizeY();
    const uint16_t previousTextColor   = getTextColor();
    const uint16_t previousTextBgColor = getTextBgColor();
    const int16_t previousCursorX      = getCursorX();
    const int16_t previousCursorY      = getCursorY();

    setFont(SmartCubeConfig::ToastFont);
    setTextSize(SmartCubeConfig::ToastSize);

    _toastLineCount  = lineCount;
    _toastAlign      = align;
    _toastPosition   = position;
    _toastTextWidth  = 0;
    _toastTextHeight = 0;
    for (uint8_t i = 0; i < lineCount; ++i)
    {
        int16_t offsetX = 0;
        int16_t offsetY = 0;
        uint16_t width  = 0;
        uint16_t height = 0;
        getTextBounds(lines[i], 0, 0, &offsetX, &offsetY, &width, &height);
        if (width == 0 || height == 0)
        {
            setFont(previousFont);
            setTextSize(previousTextSizeX, previousTextSizeY);
            setTextColor(previousTextColor, previousTextBgColor);
            setCursor(previousCursorX, previousCursorY);
            return false;
        }
        _toastLineOffsetsX[i]  = offsetX;
        _toastLineOffsetsY[i]  = offsetY;
        _toastLineWidths[i]    = width;
        _toastLineHeights[i]   = height;
        _toastTextWidth        = std::max(_toastTextWidth, width);
        _toastTextHeight      += height;
    }

    setFont(previousFont);
    setTextSize(previousTextSizeX, previousTextSizeY);
    setTextColor(previousTextColor, previousTextBgColor);
    setCursor(previousCursorX, previousCursorY);

    const int16_t maxTextWidth  = SmartCubeConfig::ScreenWidth
                                  - 2 * (SmartCubeConfig::ToastHorizontalPadding + SmartCubeConfig::ToastScreenMargin);
    const int16_t maxTextHeight = SmartCubeConfig::ScreenHeight
                                  - 2 * (SmartCubeConfig::ToastVerticalPadding + SmartCubeConfig::ToastScreenMargin);
    if (_toastTextWidth > maxTextWidth || _toastTextHeight > maxTextHeight)
    {
        return false;
    }

    _toastTextX      = _toastLineOffsetsX[0];
    _toastTextY      = _toastLineOffsetsY[0];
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

void Display::drawHorizontalLine(int16_t x, int16_t y, int16_t width, uint16_t color, HorizontalLineStyle style)
{
    if (width <= 0)
    {
        return;
    }

    if (style == HorizontalLineStyle::Solid)
    {
        drawFastHLine(x, y, width, color);
        return;
    }

    for (int16_t offset = 0; offset < width; offset += SmartCubeConfig::MenuLineSpacing)
    {
        drawPixel(x + offset, y, color);
    }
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
    setContrast(settings.perDisplayContrast);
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
    if (_toastDurationMs != 0 && now - _toastStartedAt >= _toastDurationMs)
    {
        _toastActive = false;
        return;
    }

    const int16_t boxWidth  = _toastTextWidth + 2 * SmartCubeConfig::ToastHorizontalPadding;
    const int16_t boxHeight = _toastTextHeight + 2 * SmartCubeConfig::ToastVerticalPadding;
    int16_t boxX            = (SmartCubeConfig::ScreenWidth - boxWidth) / 2;
    if (_toastPosition == ToastPosition::Right)
    {
        boxX = SmartCubeConfig::ScreenWidth - boxWidth - SmartCubeConfig::ToastScreenMargin;
    }
    int16_t boxY = (SmartCubeConfig::ScreenHeight - boxHeight) / 2 - SmartCubeConfig::ToastVerticalOffset;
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
    int16_t lineTop  = boxY + (boxHeight - _toastTextHeight) / 2;
    size_t lineStart = 0;
    for (uint8_t i = 0; i < _toastLineCount; ++i)
    {
        size_t lineEnd = lineStart;
        while (_toastText[lineEnd] != '\0' && _toastText[lineEnd] != '\n')
        {
            ++lineEnd;
        }
        const char savedCharacter = _toastText[lineEnd];
        _toastText[lineEnd]       = '\0';
        int16_t lineX             = boxX + (boxWidth - _toastLineWidths[i]) / 2;
        if (_toastAlign == TextAlign::Left)
        {
            lineX = boxX + SmartCubeConfig::ToastHorizontalPadding;
        }
        setCursor(lineX - _toastLineOffsetsX[i], lineTop - _toastLineOffsetsY[i]);
        print(_toastText + lineStart);
        _toastText[lineEnd]  = savedCharacter;
        lineTop             += _toastLineHeights[i];
        lineStart            = lineEnd + 1;
    }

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

bool Display::drawIcon(uint8_t x, uint8_t y,
                       const bool (&pixels)[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth],
                       bool inverted)
{
    if (!_ready)
    {
        return false;
    }

    const int16_t iconRight  = static_cast<int16_t>(x) + SmartCubeConfig::TextBoxWidth - 1;
    const int16_t iconBottom = static_cast<int16_t>(y) + SmartCubeConfig::TextBoxHeight - 1;
    if (iconRight >= SmartCubeConfig::ScreenWidth || iconBottom >= SmartCubeConfig::ScreenHeight)
    {
        return false;
    }

    for (uint8_t row = 0; row < SmartCubeConfig::TextBoxHeight; ++row)
    {
        for (uint8_t column = 0; column < SmartCubeConfig::TextBoxWidth; ++column)
        {
            const bool corner  = (row == 0 || row == SmartCubeConfig::TextBoxHeight - 1)
                                 && (column == 0 || column == SmartCubeConfig::TextBoxWidth - 1);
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
