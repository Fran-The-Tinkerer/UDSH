
# UDSH (Universal DualSense Haptics)

UDSH is a project I'm developing to bring advanced and customizable DualSense haptic feedback to PC games across different operating systems.

The idea is to go beyond traditional controller vibration by using game events and game state information to generate customizable haptic effects.

The project consists of two parts:

- **UDSH Library:** a C++23 library for controller management, haptics and game integrations.
- **UDSH App:** a Qt 6 application for configuring controllers, effects and game-specific profiles.

## Current status

**Latest release:** v0.2.0

**Target development version:** v0.3.0

UDSH is currently in early development.

### Implemented

- C++23 library infrastructure.
- Static and shared library builds.
- CMake installation and `find_package()` support.
- Initial Qt 6 application.
- Initial Linux DualSense detection.
- Structured controller information.
- Controller model and transport identification.
- Individual HIDRAW device paths.
- Basic automated API tests using CTest.

### In development

- Controller management.
- Hardware capability detection.
- Controller communication.

Advanced haptics and adaptive trigger control have not been implemented yet.

## Planned features

- Controller and hardware capability detection.
- Advanced DualSense haptics.
- Adaptive Triggers.
- USB and Bluetooth support.
- Translation of conventional vibration into advanced haptic effects.
- Game state and event detection.
- Customizable game-specific haptic profiles.
- Visual event and haptic effect editor.
- Community-made game integrations.

## Building

Requirements:

- C++23-compatible compiler
- CMake
- Ninja
- Qt 6 Widgets

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

To run the tests:

```bash
ctest --test-dir build --output-on-failure
```

## Roadmap

- [x] Milestone 1 — Project foundation
- [x] Milestone 2 — Library infrastructure
- [x] Milestone 2.5 — Repository infrastructure
- [ ] Milestone 3 — Core and controller management (in progress)
- [ ] Milestone 4 — Haptics engine
- [ ] Milestone 4.6 — Game Integration Engine
- [ ] Milestone 5 — Graphical application
- [ ] Milestone 6 — Expansion and distribution

## Platforms

Linux is currently the main development platform.

Windows and macOS support is planned.

## License

UDSH is licensed under the Apache License 2.0.

See the [LICENSE](LICENSE) file for details.

## Disclaimer

UDSH is an independent, community-driven project and is not affiliated with, endorsed by, or sponsored by Sony Interactive Entertainment.

DualSense and PlayStation are trademarks of their respective owners.