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

`cube.begin()` initializes the display with defaults, then the Settings
terminal mounts LittleFS and loads `/smartcube.ini` (creating it with defaults
if missing). It shows startup/load messages and the resulting settings on the
OLED. If settings cannot be loaded, it reports the issue over Serial and uses
defaults. Loaded settings are applied before button polling begins.

The display checks its configured I2C address and retries initialization; if
it still fails, the controller signals failure through the buzzer and returns
`false`. Use `cube.begin(settings)` to bypass LittleFS and provide settings
directly. The startup log message and settings-summary durations are controlled
by `SettingsLogMessageDurationMs` and `SettingsScreenDurationMs`; save and
restart messages stay visible for `SettingsSaveStatusDurationMs`.

`cube.run(renderer)` repeatedly polls buttons and invokes the renderer at the
configured display refresh frequency. The renderer draws into the display
buffer and returns `true` to continue. Returning `false` saves the active
settings through the Settings terminal and restarts the ESP8266. If you manage
your own loop, call `cube.update()` frequently to service buttons and refresh
the display when due.

The display remains independent of buttons. Access each component through
`cube.display()`, `cube.buttons()`, and `cube.buzzer()`.
The active runtime settings are available through `cube.settings()`, including
for calls such as `SmartCube::readBatteryStatus(cube.settings())`.

## Display toasts

Call `cube.display().showToast("Saved")` to show a centered toast over the
renderer output. Toasts use a rounded, filled rectangle, appear slightly above
the screen center, and remain visible for 2000 ms by default. Pass a duration
in milliseconds to override it, for example `showToast("Saved", 1000)`.
Pass a duration of zero to keep a toast visible until `clearToast()` is called.
Pass a `const char *const[]` and line count to `showToast` when multiple
independently aligned lines are needed.
The menu prepares active-choice marker text (for example `> Option`) before
passing the lines to the display.
The toast is drawn after each rendered frame while active. `showToast` returns
`false` if the display is not ready, the text is empty or does not fit. The
default duration, horizontal and vertical padding,
vertical offset, and screen margin can be adjusted in `SmartCubeConfig.h`.
Call `cube.display().clearToast()` to dismiss it; the next rendered frame
replaces the overlay with the underlying content.

## Buttons

Register handlers per button with `setPressHandler`, `setClickHandler`,
`setHoldHandler`, and `setLongClickHandler`. The press handler fires once when
the debounced button becomes pressed; the click handler fires on release. A
hold handler fires once after `SmartCubeConfig::ButtonHoldHandlerMs` while the
button remains pressed. Configure this duration
to be nonzero and less than `ButtonLongClickMs`; the configuration is checked
at compile time. A registered long-click handler fires once after that
threshold and suppresses the click event on release. If no long-click handler
is registered, releasing the button emits a click even after a long hold.

```cpp
cube.buttons().setPressHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
cube.buttons().setClickHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
cube.buttons().setHoldHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
cube.buttons().setLongClickHandler(SmartCube::ButtonId::Left, onLeftClick, &cube);
```

## Buzzer and battery

`cube.begin()` initializes the buzzer pin. For standalone use, call
`Buzzer::begin()` before `Buzzer::beep()`. Beeps use `tone()` without delaying
the caller.

```cpp
SmartCube::BatteryStatus battery = SmartCube::readBatteryStatus(cube.settings());
// Read battery.voltage and battery.percentage.
```

The `SmartCube::beep()` helper remains available for compatibility with older
code.

## Configuration

Hardware-specific defaults such as display dimensions, I2C address, button pins,
buzzer pin, and ADC settings are defined in `src/SmartCubeConfig.h`. Runtime
settings use those defaults unless overridden by `/smartcube.ini` in LittleFS.
`cube.begin()` loads this file and creates it with default values on first boot
when it is missing. If the file is invalid, the controller reports the problem
over Serial and continues with defaults.

The INI file supports display refresh rate and contrast, button debounce and
long-click timing, buzzer frequency and duration, and battery divider and
voltage calibration. For example:

```ini
[display]
refresh_hz=20
contrast=200

[buttons]
debounce_ms=20
long_click_ms=2000

[buzzer]
frequency_hz=1000
duration_ms=100

[battery]
divider_top_ohms=220000
divider_bottom_ohms=56000
voltage_maximum=4.1
voltage_minimum=3.0
```

`SettingsStore::load()` and `SettingsStore::save()` can also be used directly
with a mounted ESP8266 filesystem. Missing keys retain their defaults;
malformed or out-of-range values reject the file and leave defaults in use.
`Settings::writeIni(Print&)` streams the settings to a print-compatible
destination without building a duplicate INI string in memory.
