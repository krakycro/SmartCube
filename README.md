# SmartCube

SmartCube is an ESP8266 PlatformIO project managed through Bazel. Bazel provides
a consistent, pinned way to run PlatformIO on Windows and Linux; you do not
need to install PlatformIO or Python yourself.

The firmware project is configured in `platformio.ini`, with its application
under `project/pio` and the reusable SmartCube PlatformIO library under
`project/library`. The library provides display management, battery status,
non-blocking buzzer sounds, and debounced click/long-click events for three
buttons. Its `SmartCube::Controller` coordinates component initialization and
the display/button event loop. Hardware and timing defaults are centralized in
`SmartCubeConfig.h`.

## Prerequisite

Install **Bazelisk** and make the `bazelisk` command available on your `PATH`.
Bazelisk reads `.bazelversion` and downloads the required Bazel version
automatically. The repository's installers use Bazelisk 1.27.0.

**Windows PowerShell:**

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\install-bazelisk.ps1
```

**Linux:**

```sh
bash tools/install-bazelisk.sh
```

On Windows, the installer adds Bazelisk to your user `PATH`. On Linux, it
installs to `~/.local/bin` and prints a `PATH` update if needed. Open a new
terminal after installation if the command is not available.

The utility installers are also useful on a clean machine, or when their tools
are needed for formatting or USB access from WSL. They are optional if the
required tools are already installed:

**Windows PowerShell (Administrator):**

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\install-utilities.ps1
```

**Linux:**

```sh
bash tools/install-utilities.sh
```

The Windows script installs USBIPD-WIN and configures `clang-format` (requires
the Microsoft C/C++ VS Code extension). The Linux script installs basic
utilities and `clang-format` through `apt`.

## Build the firmware

Run commands from the repository root.

**Windows PowerShell:**

```powershell
bazelisk run --config=windows //:pio -- build
```

**Linux:**

```sh
bazelisk run --config=linux //:pio -- build
```

On its first run, Bazel and PlatformIO download their pinned dependencies.
Subsequent runs reuse the local caches.

## Generate SmartCube settings

The checked-in LittleFS file at `project/pio/data/smartcube.ini` can be
regenerated from the runtime defaults in `SmartCubeConfig.h`:

```sh
bazelisk run //:generate_smartcube_ini
```

This overwrites the checked-in INI with generated defaults.

## Update only SmartCube settings

The firmware can receive a settings file over USB serial without reflashing the
LittleFS partition. First flash firmware that includes the serial settings
receiver, then keep the board running and run:

**Windows PowerShell:**

```powershell
bazelisk run --config=windows //:upload_smartcube_ini -- COM3
```

**Linux:**

```sh
bazelisk run --config=linux //:upload_smartcube_ini -- /dev/ttyUSB0
```

The command sends `project/pio/data/smartcube.ini`, validates it on the device,
writes only `/smartcube.ini`, and restarts the board. It does not replace other
LittleFS files. Do not run it while another program is using the serial port.

## Upload to the board

Connect the ESP8266 and use its serial port.

**Windows:** Find the port in Device Manager under **Ports (COM & LPT)**, then
pass it to the upload command. For example:

```powershell
bazelisk run --config=windows //:pio -- upload COM3
```

**Linux:** Find the serial device (commonly `/dev/ttyUSB0` or `/dev/ttyACM0`)
and pass that path:

```sh
bazelisk run --config=linux //:pio -- upload /dev/ttyUSB0
```

Replace the example port with the one for your board. On Linux, your user may
need serial-port permissions (often via the `dialout` group).

### Uploading from WSL

To flash from WSL, install USBIPD-WIN on Windows, then in an Administrator
PowerShell bind the board once using its BUSID:

```powershell
usbipd list
usbipd bind --busid <BUSID>
```

Attach it to WSL when you want to use it there:

```powershell
usbipd attach --wsl --busid <BUSID>
```

In WSL, find the serial device and run the Linux upload command above. In
`usbipd list`, **Shared** means the device is available to attach; **Attached**
means it is connected to WSL and unavailable to Windows. Detach it from WSL
with `usbipd detach --busid <BUSID>` before uploading from Windows.

## What is managed for you

Bazel/Bazelisk manages:

- The Bazel version in `.bazelversion` (currently 8.4.2).
- Python 3.12 and PlatformIO Core 6.2.0, including the pinned Python
  dependencies in `platformio_requirements.txt`.
- Bazel rules and toolchain dependencies declared in `MODULE.bazel`.
- Buildifier 10.3.0 for the Bazel formatting and check targets.
- The LLVM 23.1.5 and Windows LLVM-MinGW 20261202 C/C++ toolchains declared
  for other Bazel targets; these are not used to compile the ESP8266 firmware.

PlatformIO, configured by `platformio.ini`, manages the firmware-specific
packages: ESP8266 platform 4.2.1, the Arduino framework, compiler/upload tools,
and the libraries for the `d1_mini_lite` environment (ArduinoJson 7.4.3,
Adafruit SSD1306 2.5.18, and NTPClient 3.2.1). These are separate from the
Bazel C/C++ toolchains.

## Editor and formatting setup

VS Code format-on-save is configured for C/C++ and Starlark. The recommended
extensions are listed in `.vscode/extensions.json`. For format-on-save, install
the local formatter tools manually; they are not installed automatically by
opening the workspace.

Run the matching scripts from the repository root:

| Tool | Windows PowerShell | Linux |
| --- | --- | --- |
| Buildifier | `powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\install-buildifier.ps1` | `bash tools/install-buildifier.sh` |
| clang-format and utilities | `powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\install-utilities.ps1` | `bash tools/install-utilities.sh` |

The Windows utilities script requires Administrator PowerShell and installs
USBIPD-WIN as well as making `clang-format` available. It obtains
`clang-format.exe` from the Microsoft C/C++ VS Code extension, so install that
extension first. On Linux, the utilities script installs `clang-format` and
other basic packages through `apt`.

The Buildifier scripts install the formatter on `PATH` for VS Code. Bazel also
downloads its pinned Buildifier when running the repository's Bazel formatting
targets. Restart VS Code after installing tools if it does not detect them.

Check or fix Bazel/Starlark formatting with:

```sh
bazelisk test //:buildifier.check
bazelisk run //:buildifier.fix
```
