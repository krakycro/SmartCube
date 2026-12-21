#include <Arduino.h> // Include the core Arduino library

#include <SmartCube.h>

#include "SmartCube/cubeDemo.h"

SmartCube::Controller smartCube;

void setup()
{
    Serial.begin(SmartCubeConfig::SerialSettingsUploadBaudRate);

    if (!smartCube.begin())
    {
        for (;;)
            delay(1000);
    }
    // smartCube.update();
}

void loop()
{
    smartCube.run(configCubeDemo, initCubeDemo, interactiveCubeDemo);
}
