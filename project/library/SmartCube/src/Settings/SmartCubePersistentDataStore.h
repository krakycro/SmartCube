#pragma once

#include <Arduino.h>

namespace SmartCube
{

struct PersistentData
{
    uint32_t magic = 0x534D4350UL;
    uint32_t version = 1;
    bool beepMuted = false;
    uint32_t checksum = 0;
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
