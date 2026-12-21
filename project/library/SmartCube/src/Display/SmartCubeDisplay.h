#pragma once

#include <Adafruit_SSD1306.h>

#include "../SmartCubeConfig.h"

namespace SmartCube
{

class Display : public Adafruit_SSD1306
{
  public:
    Display();

    bool begin(uint8_t contrast = SmartCubeConfig::OledContrast, uint8_t color = SmartCubeConfig::OledColor,
               unsigned long refreshIntervalMs = 1000UL / SmartCubeConfig::DisplayRefreshFrequencyHz);
    void setRuntimeConfiguration(uint8_t contrast, uint8_t color, unsigned long refreshIntervalMs);
    void refreshNow();
    void update();

  private:
    void refresh(unsigned long now);

    unsigned long _lastRefreshAt;
    unsigned long _refreshIntervalMs;
    bool _ready;
    bool _refreshed;
};

} // namespace SmartCube
