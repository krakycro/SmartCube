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

VS Code can format Bazel files on save and apply Buildifier lint fixes. It
resolves the `buildifier` executable from `PATH`. Run the **Install Buildifier**
task once on Windows or Linux; the task downloads the pinned host-native
Buildifier 10.3.0 binary and verifies its SHA-256. Restart VS Code after
installation if it was already open.
