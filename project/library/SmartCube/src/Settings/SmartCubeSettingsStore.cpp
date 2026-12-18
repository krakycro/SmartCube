#include "SmartCubeSettingsStore.h"

namespace SmartCube
{

namespace
{

const char *const SettingsFilePath  = "/smartcube.ini";
const char *const TemporaryFilePath = "/smartcube.ini.tmp";
const char *const SerialUploadPath  = "/smartcube.ini.upload";

SettingsLoadResult parseSettings(Stream &source, Settings &settings)
{
    Settings loaded;
    String section;
    while (source.available())
    {
        String line = source.readStringUntil('\n');
        line.trim();
        if (line.length() == 0 || line[0] == '#' || line[0] == ';')
        {
            continue;
        }

        if (line[0] == '[' && line[line.length() - 1] == ']')
        {
            section = line.substring(1, line.length() - 1);
            section.trim();
            continue;
        }

        const int separator = line.indexOf('=');
        if (separator <= 0)
        {
            return SettingsLoadResult::Invalid;
        }

        String key   = line.substring(0, separator);
        String value = line.substring(separator + 1);
        key.trim();
        value.trim();
        String qualifiedName = section;
        if (qualifiedName.length() > 0)
        {
            qualifiedName += '.';
        }
        qualifiedName += key;

        if (!loaded.setValue(qualifiedName, value))
        {
            return SettingsLoadResult::Invalid;
        }
    }

    if (!loaded.isValid())
    {
        return SettingsLoadResult::Invalid;
    }

    settings = loaded;
    return SettingsLoadResult::Loaded;
}

} // namespace

const char *SettingsStore::filePath()
{
    return SettingsFilePath;
}

SettingsLoadResult SettingsStore::load(fs::FS &filesystem, Settings &settings) const
{
    if (!filesystem.exists(SettingsFilePath))
    {
        return SettingsLoadResult::NotFound;
    }

    File file = filesystem.open(SettingsFilePath, "r");
    if (!file)
    {
        return SettingsLoadResult::Invalid;
    }

    const SettingsLoadResult result = parseSettings(file, settings);
    file.close();
    return result;
}

bool SettingsStore::save(fs::FS &filesystem, const Settings &settings) const
{
    if (!settings.isValid())
    {
        return false;
    }

    File file = filesystem.open(TemporaryFilePath, "w");
    if (!file)
    {
        return false;
    }

    const bool written = settings.writeIni(file);
    file.close();

    if (!written)
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    if (filesystem.exists(SettingsFilePath) && !filesystem.remove(SettingsFilePath))
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    if (!filesystem.rename(TemporaryFilePath, SettingsFilePath))
    {
        filesystem.remove(TemporaryFilePath);
        return false;
    }

    return true;
}

bool SettingsStore::receive(fs::FS &filesystem, Stream &source, size_t size, Settings &settings) const
{
    if (size == 0 || size > SmartCubeConfig::SerialSettingsUploadMaxBytes)
    {
        return false;
    }

    File upload = filesystem.open(SerialUploadPath, "w");
    if (!upload)
    {
        return false;
    }

    size_t received             = 0;
    unsigned long lastByteAt    = millis();
    bool writeSucceeded         = true;
    while (received < size)
    {
        if (source.available())
        {
            const int value = source.read();
            if (value < 0 || upload.write(static_cast<uint8_t>(value)) != 1)
            {
                writeSucceeded = false;
                break;
            }
            ++received;
            lastByteAt = millis();
        }
        else if (millis() - lastByteAt >= SmartCubeConfig::SerialSettingsUploadTimeoutMs)
        {
            writeSucceeded = false;
            break;
        }
        else
        {
            delay(1);
        }
    }
    upload.close();

    if (!writeSucceeded)
    {
        filesystem.remove(SerialUploadPath);
        return false;
    }

    File staged = filesystem.open(SerialUploadPath, "r");
    if (!staged)
    {
        filesystem.remove(SerialUploadPath);
        return false;
    }

    Settings loaded;
    const SettingsLoadResult result = parseSettings(staged, loaded);
    staged.close();
    filesystem.remove(SerialUploadPath);
    if (result != SettingsLoadResult::Loaded || !save(filesystem, loaded))
    {
        return false;
    }

    settings = loaded;
    return true;
}

} // namespace SmartCube
