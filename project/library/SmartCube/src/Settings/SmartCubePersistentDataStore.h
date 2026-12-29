#pragma once

#include <Arduino.h>

namespace SmartCube
{

struct PersistentData
{
    uint32_t magic;
    uint32_t version;
    bool beepMuted;
    uint32_t checksum;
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
