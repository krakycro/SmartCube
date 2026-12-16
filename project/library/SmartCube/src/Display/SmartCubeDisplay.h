#pragma once

#include <Adafruit_SSD1306.h>

#include "../SmartCubeConfig.h"

namespace SmartCube {

class Display : public Adafruit_SSD1306 {
  public:
    Display();

    bool begin();
    void update();

  private:
    void refresh(unsigned long now);

    unsigned long _lastRefreshAt;
    bool _ready;
    bool _refreshed;
};

} // namespace SmartCube
