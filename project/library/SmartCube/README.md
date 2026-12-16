# SmartCube

SmartCube is a PlatformIO Arduino library for ESP8266 projects. It provides
OLED display management, three-button controls, buzzer sounds, and battery
status readings. `SmartCube::Controller` coordinates startup and the main
display/button loop.

## Features

- OLED initialization, I2C checks, retries, and rate-limited refresh.
- Three independently handled buttons with debounced click and optional
  long-click events.
- Configurable buzzer with non-blocking tones.
- Battery voltage and percentage readings.
- Central hardware and timing settings in `src/SmartCubeConfig.h`.

## Requirements

- Arduino framework on ESP8266.
- Adafruit SSD1306, declared as a library dependency in `library.json`.

## Quick start

```cpp
#include <SmartCube.h>

SmartCube::Controller cube;
bool cubeReady = false;

void onLeftClick(SmartCube::ButtonId, void* context) {
    static_cast<SmartCube::Controller*>(context)->buzzer().beep();
}

bool drawFrame(SmartCube::Controller& cube) {
    SmartCube::Display& display = cube.display();
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("SmartCube");
    return true;
}

void setup() {
    Serial.begin(115200);
    cubeReady = cube.begin();
    if (!cubeReady) {
        Serial.println("SmartCube initialization failed");
        return;
    }

    cube.buttons().setClickHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
}

void loop() {
    if (cubeReady) {
        cube.run(drawFrame);
    } else {
        delay(1000);
    }
}
```

## Controller lifecycle

`cube.begin()` initializes the buzzer, buttons, and display. The display checks
its configured I2C address and retries initialization; if it still fails, the
controller signals failure through the buzzer and returns `false`.

`cube.run(renderer)` repeatedly polls buttons and invokes the renderer at the
configured display refresh frequency. The renderer draws into the display
buffer and returns `true` to continue or `false` to exit the run loop. If you
manage your own loop, call `cube.update()` frequently to service buttons and
refresh the display when due.

The display remains independent of buttons. Access each component through
`cube.display()`, `cube.buttons()`, and `cube.buzzer()`.

## Buttons

Register handlers per button with `setClickHandler` and
`setLongClickHandler`. A registered long-click handler fires once after the
configured hold duration and suppresses the click event on release. If no
long-click handler is registered, releasing the button emits a click even after
a long hold.

```cpp
cube.buttons().setClickHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
cube.buttons().setLongClickHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
```

## Buzzer and battery

`cube.begin()` initializes the buzzer pin. For standalone use, call
`Buzzer::begin()` before `Buzzer::beep()`. Beeps use `tone()` without delaying
the caller.

```cpp
SmartCube::BatteryStatus battery = SmartCube::readBatteryStatus();
// Read battery.voltage and battery.percentage.
```

The `SmartCube::beep()` helper remains available for compatibility with older
code.

## Configuration

Edit `src/SmartCubeConfig.h` to change display dimensions and refresh frequency,
button pins and timing, buzzer settings, or battery ADC/divider values.
