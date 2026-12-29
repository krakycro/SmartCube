#include <Arduino.h> // Include the core Arduino library

#include <SmartCube.h>

#include "SmartCube/cubeDemo.h"
#include "SmartCube/cubeMenu.h"
#include "SmartCube/cubeTerminal.h"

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
    switch (smartCube.getChannelStatus())
    {
    case SmartCube::ControlCHannels::CH_MAIN:
        smartCube.run(configCubeDemo, initCubeDemo, interactiveCubeDemo);
        break;
    case SmartCube::ControlCHannels::CH_MENU:
        smartCube.run(configCubeMenu, initCubeMenu, interactiveCubeMenu);
        break;
    case SmartCube::ControlCHannels::CH_INIT:
    default:
        smartCube.run(configCubeTerminal, initCubeTerminal, interactiveCubeTerminal);
        break;
    }
}
