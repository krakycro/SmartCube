#include <Arduino.h> // Include the core Arduino library

#include <SmartCube.h>

#include "SmartCube/cubeDemo.h"

SmartCube::Controller smartCube;

void setup() {
    if (!smartCube.begin()) {
        for (;;)
            delay(1000);
    }
    smartCube.display().setCursor(0, 0);
    smartCube.update();
}

void loop() { smartCube.run(interactiveCubeDemo); }
