#pragma once

#include <Arduino.h>

#include "SmartCubeConfig.h"

namespace SmartCube
{

enum class PersistentFieldId : uint8_t
{
    None,
    BeepMuted,
    Brightness
};

struct PersistentData
{
    uint32_t magic     = 0x534D4350UL;
    uint32_t version   = 1;
    bool beepMuted     = SmartCubeConfig::Buzzer::BeepMuted;
    uint8_t brightness = SmartCubeConfig::OledContrast;
    uint32_t checksum  = 0;
};

class PersistentDataStore
{
  public:
    bool load(PersistentData &data) const;
    bool save(const PersistentData &data) const;

  private:
    static uint32_t calculateChecksum(const PersistentData &data);
};

} // namespace SmartCube
