# SmartCube C

A minimal C project built with Bazelisk. Bazelisk reads `.bazelversion` and
downloads the matching Bazel release when needed. On Windows x86-64, Bazel
fetches the pinned LLVM-MinGW 20261202 toolchain from its public GitHub release
and uses it to build the sample; no local MSVC or MSYS2 installation is
required. The archive is SHA-256 verified. Other platforms use their default
local C toolchain.

Build and run the sample:

```sh
bazelisk build //project:hello
bazelisk run //project:hello
```

Select an explicit target platform when needed:

```sh
bazelisk build --config=linux //project:hello
bazelisk build --config=windows //project:hello
```

The Linux toolchain uses the host's local GCC-compatible tools. The Windows
toolchain uses the pinned LLVM-MinGW download. Platform files are available at
`//toolchain:linux_x86_64` and `//toolchain:windows_x86_64`.

On a clean WSL instance, run the **Install WSL Build Utilities** VS Code task
or execute:

```sh
bash tools/install-utilities.sh
```

VS Code can format Bazel files on save and apply Buildifier lint fixes. It
resolves the `buildifier` executable from `PATH`. Run the **Install Buildifier**
task once on Windows or Linux; the task downloads the pinned host-native
Buildifier 10.3.0 binary and verifies its SHA-256. Restart VS Code after
installation if it was already open.

On Linux, run the **Install Bazelisk (Linux)** task to install the pinned
Bazelisk 1.27.0 binary in `~/.local/bin`. Python 3.12 is downloaded and
managed as a Bazel toolchain, like the LLVM-MinGW C/C++ toolchain; no host
`python3-venv` package is required. Restart VS Code after installation if it
was already open.

## Clean WSL setup

The project can be built inside WSL or Windows, but firmware upload from WSL
requires linking the USB serial adapter into WSL.

In Windows PowerShell, running as Administrator, install USBIPD-WIN once:

```powershell
winget install --interactive --exact dorssel.usbipd-win
```

The repository also provides this installer as **Install Windows Build Utilities**
or:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass `
  -File .\tools\install-utilities.ps1
```

Close and reopen PowerShell if `usbipd` is not found. List Windows USB devices
and identify the ESP8266 or USB-to-UART adapter:

```powershell
usbipd list
```

Using its BUSID, bind and attach it to WSL:

```powershell
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```

The device may need to be detached and reattached after reconnecting the
board or restarting WSL. In WSL, verify that the serial device appeared:

```sh
ls -l /dev/ttyUSB* /dev/ttyACM* 2>/dev/null
bazelisk run --config=linux //:pio -- upload /dev/ttyUSB0
```

Replace `/dev/ttyUSB0` with the detected device. Install the serial utilities
and permission setup on a clean WSL instance:

```sh
bash tools/install-utilities.sh
bash tools/install-bazelisk.sh
sudo usermod -aG dialout "$USER"
```

Restart WSL after changing the `dialout` group membership:

```powershell
wsl --shutdown
```

If `dialout` membership is not available, serial access may need to be granted
temporarily with `sudo`; do not run the normal build under `sudo`. USBIPD-WIN
must remain attached to Windows WSL, while the build and upload commands run
inside WSL.

## PlatformIO wrapper

The experimental PlatformIO wrapper is downloaded through Bazel's Python
dependency manager. PlatformIO Core is pinned to 6.2.0 and Python 3.12 is used.
The ESP8266 platform and libraries are also pinned in `platformio.ini`.

Build the firmware:

```sh
bazelisk run --config=linux //:pio -- build
```

Upload on Linux/WSL:

```sh
bazelisk run --config=linux //:pio -- upload /dev/ttyUSB0
```

The actual firmware compilation remains owned by PlatformIO/SCons. Bazel
downloads and launches PIO Core, while PIO downloads target-specific native
packages, compilers, frameworks, and libraries into its local PlatformIO
storage.
