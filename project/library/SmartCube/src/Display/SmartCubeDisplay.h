#pragma once

#include <Adafruit_SSD1306.h>

#include "../Settings/SmartCubeSettings.h"
#include "../SmartCubeConfig.h"

namespace SmartCube
{

struct Settings;

enum class TextAlign : uint8_t
{
    Left,
    Center,
    Right
};

enum class HorizontalLineStyle : uint8_t
{
    Solid,
    Dotted
};

enum class ToastPosition : uint8_t
{
    Center,
    Right
};

class Display : public Adafruit_SSD1306
{
  public:
    Display();

    bool begin(const Settings &settings);
    void setRuntimeConfiguration(const Settings &settings);
    void setContrast(uint8_t contrast);
    bool showToast(const char *text, unsigned long durationMs = SmartCubeConfig::ToastDefaultDurationMs);
    bool showToast(const char *const *lines, uint8_t lineCount, TextAlign align, ToastPosition position,
                   unsigned long durationMs = SmartCubeConfig::ToastDefaultDurationMs);
    void clearToast();
    void refreshNow();
    void update(const Settings &settings);
    void drawHorizontalLine(int16_t x, int16_t y, int16_t width, uint16_t color,
                            HorizontalLineStyle style = HorizontalLineStyle::Solid);
    bool drawText(uint8_t x, uint8_t y, const char *text, bool inverted = false, TextAlign align = TextAlign::Left);
    bool drawIcon(uint8_t x, uint8_t y,
                  const bool (&pixels)[SmartCubeConfig::TextBoxHeight][SmartCubeConfig::TextBoxWidth],
                  bool inverted = false);

  private:
    void drawToast(const Settings &settings, unsigned long now);
    void refresh(unsigned long now);

    unsigned long _lastRefreshAt;
    unsigned long _refreshIntervalMs;
    uint8_t _configuredContrast;
    unsigned long _toastStartedAt;
    unsigned long _toastDurationMs;
    int16_t _toastTextX;
    int16_t _toastTextY;
    uint16_t _toastTextWidth;
    uint16_t _toastTextHeight;
    char _toastText[128];
    uint8_t _toastLineCount;
    int16_t _toastLineOffsetsX[4];
    int16_t _toastLineOffsetsY[4];
    uint16_t _toastLineWidths[4];
    uint16_t _toastLineHeights[4];
    TextAlign _toastAlign;
    ToastPosition _toastPosition;
    bool _ready;
    bool _refreshed;
    bool _toastActive;
};

} // namespace SmartCube
