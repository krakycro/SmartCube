#pragma once

#include <FS.h>

#include "SmartCubeSettings.h"

namespace SmartCube
{

enum class SettingsLoadResult : uint8_t
{
    Loaded,
    NotFound,
    Invalid
};

class SettingsStore
{
  public:
    static const char *filePath();

    SettingsLoadResult load(fs::FS &filesystem, Settings &settings) const;
    bool save(fs::FS &filesystem, const Settings &settings) const;
    bool receive(fs::FS &filesystem, Stream &source, size_t size, Settings &settings) const;
};

} // namespace SmartCube
