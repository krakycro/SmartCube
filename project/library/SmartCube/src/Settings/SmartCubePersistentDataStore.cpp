#include <EEPROM.h>

#include "SmartCubePersistentDataStore.h"

namespace SmartCube
{

namespace
{

constexpr uint32_t DataMagic   = 0x534D4350UL;
constexpr uint32_t DataVersion = 1;
constexpr size_t EepromSize    = 64;

} // namespace

bool PersistentDataStore::load(PersistentData &data) const
{
    EEPROM.begin(EepromSize);
    EEPROM.get(0, data);
    EEPROM.end();

    if (data.magic != DataMagic || data.version != DataVersion || data.checksum != calculateChecksum(data))
    {
        data = {DataMagic, DataVersion, false, 0};
        data.checksum = calculateChecksum(data);
        return false;
    }

    return true;
}

bool PersistentDataStore::save(const PersistentData &data) const
{
    PersistentData writable = data;
    writable.magic          = DataMagic;
    writable.version        = DataVersion;
    writable.checksum       = calculateChecksum(writable);

    EEPROM.begin(EepromSize);
    EEPROM.put(0, writable);
    const bool saved = EEPROM.commit();
    EEPROM.end();
    return saved;
}

uint32_t PersistentDataStore::calculateChecksum(const PersistentData &data)
{
    return data.magic ^ data.version ^ (data.beepMuted ? 0xA5A5A5A5UL : 0);
}

} // namespace SmartCube
