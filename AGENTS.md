# Agent Guide

## Project summary

SmartCube is an ESP8266 Arduino firmware project for a Wemos D1 mini Lite.
The application is under `project/pio`, while reusable components live under
`project/library/SmartCube`. `SmartCube::Controller` owns the display, buttons,
buzzer, settings, and channel/render-loop coordination.

The primary firmware target is `d1_mini_lite`, defined in `platformio.ini`.
The repository also contains Bazel wrappers for pinned PlatformIO tooling,
settings generation, settings upload, formatting checks, and demo targets.

## Before editing

- Read the relevant header and implementation together; public behavior is
  often split across `*.h`/`*.cpp` pairs.
- Inspect callers before changing public APIs. Search all project references,
  including `project/pio` application code.
- Keep application-specific channel code in `project/pio/SmartCube`; keep
  reusable hardware-independent behavior in `project/library/SmartCube`.
- Reuse existing component APIs and `SmartCubeConfig.h` constants. Do not add
  duplicate hardware, timing, or layout constants in `.cpp` files.
- Put compile-time hardware, timing, capacity, layout, and default values in
  `SmartCubeConfig.h`. Use descriptive names and group related values by
  subsystem. Runtime overrides belong in `Settings`/LittleFS INI, while
  durable application values belong in `PersistentData`/EEPROM.
- Distinguish configuration, runtime settings, and persistent data:
  - `SmartCubeConfig.h` supplies compile-time defaults and physical limits.
  - `Settings` supplies runtime-configurable values loaded from LittleFS.
  - `PersistentData` supplies durable application state loaded from EEPROM.
  Do not blur these three layers or write one layer's responsibilities into
  another.
- Preserve compatibility with ESP8266/Arduino APIs and the configured 1 MB
  flash layout. Avoid features that require a newer C++ runtime or heap-heavy
  abstractions.
- Avoid unrelated cleanup. The repository can contain active refactors and
  pre-existing issues; do not silently normalize unrelated code.

## Build and validation

Run from the repository root.

Preferred pinned build:

```powershell
bazelisk run --config=windows //:pio -- build
```

Linux:

```sh
bazelisk run --config=linux //:pio -- build
```

Direct PlatformIO is available after installing/restoring the environment:

```sh
python -m platformio run
```

For a final change, run the smallest relevant build first and rerun after API
or header changes. A successful build is mandatory for C/C++ changes. Also run
`git diff --check` and inspect the final diff.

Do not treat `.pio/build` or `.pio/libdeps` as source. They are generated
dependencies/build outputs. Do not edit library dependency source under
`.pio/libdeps`.

Formatting:

- C/C++ formatting follows `.clang-format`.
- Use clang-format for touched C/C++ files when available.
- Bazel/Starlark formatting checks use `bazelisk test //:buildifier.check`.
- Formatting fixes must not introduce unrelated changes.

## Architecture and ownership

- `Controller` is the top-level coordinator. Prefer exposing component
  references through `display()`, `buttons()`, `buzzer()`, and `settings()`.
- Startup and setup are timing-sensitive. Keep initialization ordered,
  deterministic, and failure-aware. `Controller` should coordinate display,
  button, and buzzer startup; application channels should not reimplement
  component initialization or timing policy.
- Controller rendering loops should poll buttons and scheduled/controller-owned
  work without relying on blocking delays. Keep startup diagnostics and
  human-visible status delays explicit and limited.
- Keep hardware state transitions centralized:
  - display readiness/contrast/render scheduling in `Display`/`Controller`;
  - button debouncing and event classification in `ButtonController`;
  - buzzer tone scheduling and queueing in `Buzzer`/`Controller`;
  - settings/persistent-data loading and saving in their dedicated stores.
- Channel/application code should request actions through stable APIs rather
  than manipulating hardware registers or component internals.
- The controller owns orchestration, not every application policy. Channel
  implementations may own channel-specific state and behavior, but shared
  hardware timing, queueing, polling, and lifecycle behavior should stay in
  reusable components/controller.
- `project/pio/main.cpp` selects controller channels. Channel configuration,
  initialization, and rendering are supplied by `config*`, `init*`, and
  `interactive*` functions.
- Display code is rendering-oriented. It should not own menu selection or
  application interaction state.
- Menu code owns menu selection, choice state, and text/marker preparation.
  The display should receive prepared text and render it.
- Button handlers should remain short and non-blocking. Button state and timing
  belong in `ButtonController`.
- Buzzer and timing effects should avoid blocking controller/render loops.
  Controller-owned queues or scheduled state transitions are preferable to
  `delay`-based sequences in application callbacks.
- Settings and persistent data are separate concerns:
  - `Settings`/`SettingsStore` cover runtime/LittleFS INI configuration.
  - `PersistentData`/`PersistentDataStore` cover EEPROM-backed values.
  Preserve magic/version/checksum validation and migrate deliberately.

## Non-blocking and embedded constraints

- Keep loops and callbacks responsive on an ESP8266. Avoid blocking I/O,
  unbounded loops, large allocations, and unnecessary `String` construction.
- Respect 1 MB flash and limited RAM. Check stack/heap implications for
  arrays, buffers, toast text, menus, and queue sizes.
- Use `millis()`-based state timing instead of blocking delays in controller,
  button, display, and channel loops where possible.
- Keep array bounds and null-terminations explicit. Use fixed-size buffers
  with checked lengths.
- Check overflow and modulo behavior for counters, timers, queue indices,
  choice indexes, and EEPROM records.
- When a public API accepts pointers or arrays, validate null pointers and
  counts before indexing.
- Add `const` for read-only API/state where practical, but do not make render
  methods mutate state through `const` unless the state is explicitly mutable
  and the design requires it.

## Display and menu quality

- Keep OLED coordinates and dimensions in `SmartCubeConfig.h` or derive them
  from configured dimensions.
- Toast text must be measured before rendering and must fit configured
  horizontal/vertical bounds.
- Menu `Choice` items require valid `choices` and `choiceCount`.
- Multi-line display APIs should own alignment and layout; menu code should
  prepare content and active markers such as `> `.
- Long text must be bounded or truncated according to existing menu limits.
- Avoid coupling menu actions to labels. Prefer stable IDs/actions such as
  `persistentField` or `MenuItemAction`.
- Confirm that navigation, back/cancel, selection, callback, and toast-clear
  behavior remain consistent across menu state transitions.

## Persistent-data quality

- A persistent record must validate magic, version, and checksum.
- Adding/removing fields changes the record layout. Update defaults, checksum
  calculation, EEPROM size, migration behavior, and all load/save callers
  together.
- Do not use direct EEPROM writes from scattered application code. Centralize
  load/save operations and minimize writes to reduce flash wear.
- For background-generated values, define whether the value is in-memory only,
  periodically saved, or saved immediately.
- Keep menu UI state and persisted data synchronized on load/reset/save.
- Do not assume a changed struct layout is backward-compatible.

## Settings quality

- Runtime settings are loaded from LittleFS `/smartcube.ini`.
- `Settings::isValid()` and `Settings::setValue()` enforce ranges.
- Keep generated INI data in sync with `SmartCubeConfig.h` defaults.
- `project/pio/data/smartcube.ini` is checked-in data, not build output.
- Settings upload is serial-based and should not be used while another process
  owns the serial port.

## Testing expectations

There is no dedicated unit-test suite in the current repository. Validate
changes with:

1. The smallest relevant firmware build.
2. A full `d1_mini_lite` build before completion.
3. `git diff --check`.
4. Manual hardware review for timing, OLED layout, buttons, buzzer, EEPROM,
   and serial behavior when those surfaces change.

For embedded behavior that cannot be proven by compilation, state the
limitation and describe the hardware check needed.

## Documentation

- Update directly related README documentation when public APIs or behavior
  changes.
- Keep `README.md`, `project/library/SmartCube/README.md`, and code examples
  consistent.
- Update `SmartCubeConfig.h` comments and static assertions when timing or
  capacity constraints change.
- Do not update generated dependency/build output as documentation.

## Session and git safety

- Inspect `git status` before editing and preserve unrelated user changes.
- Make surgical changes; do not revert or rewrite unrelated work.
- Do not commit or upload unless explicitly requested.
- Do not add secrets, serial ports, credentials, generated binaries, or local
  `.pio` output to source changes.
- Prefer exact file/range references in summaries. Mention build commands and
  their outcomes.
