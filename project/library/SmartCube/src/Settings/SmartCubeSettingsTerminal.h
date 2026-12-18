#pragma once

#include "SmartCubeSettings.h"

namespace SmartCube
{

class Display;

class SettingsTerminal
{
  public:
    Settings load(Display &display) const;
    void save(Display &display, const Settings &settings) const;
    bool pollSerialUpload(Display &display, Settings &settings) const;
    void showSettings(Display &display, const Settings &settings, const char *source) const;

    void showMessage(Display &display, const char *title, const char *message,
                     unsigned long durationMs = SmartCubeConfig::SettingsLogMessageDurationMs) const;
};

} // namespace SmartCube
