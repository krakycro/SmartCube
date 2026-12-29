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
    Right
};

class Display : public Adafruit_SSD1306
{
  public:
    Display();

    bool begin(const Settings &settings);
    void setRuntimeConfiguration(const Settings &settings);
    bool showToast(const char *text, unsigned long durationMs = SmartCubeConfig::ToastDefaultDurationMs);
    void clearToast();
    void refreshNow();
    void update(const Settings &settings);
    bool drawText(uint8_t x, uint8_t y, const char *text, bool inverted, TextAlign align = TextAlign::Left);
    bool drawIcon(uint8_t x, uint8_t y, const bool (&pixels)[10][10], bool inverted = false);

  private:
    void drawToast(const Settings &settings, unsigned long now);
    void refresh(unsigned long now);

    unsigned long _lastRefreshAt;
    unsigned long _refreshIntervalMs;
    unsigned long _toastStartedAt;
    unsigned long _toastDurationMs;
    int16_t _toastTextX;
    int16_t _toastTextY;
    uint16_t _toastTextWidth;
    uint16_t _toastTextHeight;
    char _toastText[64];
    bool _ready;
    bool _refreshed;
    bool _toastActive;
};

} // namespace SmartCube
