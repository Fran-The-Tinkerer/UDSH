
# UDSH (Universal DualSense Haptics)

UDSH is an open-source project I'm developing to bring better haptic feedback to PC games, starting with the DualSense.

The idea is to go beyond traditional controller vibration by using game events and game state information to generate customizable haptic effects.

The project consists of two parts:

- **UDSH Library:** a C++23 library for controller management, haptics and game integrations.
- **UDSH App:** a Qt 6 application for configuring controllers, effects and game-specific profiles.

## Current status

Version: 0.2.0

The project is still in early development. The library infrastructure and the initial Qt application are working, but controller communication and haptic effects have not been implemented yet.

The project also includes basic API tests using CTest.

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
- Support for other controllers.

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

- [x] Project foundation
- [x] Library infrastructure
- [ ] Repository infrastructure
- [ ] Core and controller management
- [ ] Haptics engine
- [ ] Graphical application
- [ ] Game integrations
- [ ] Distribution

## Platforms

Linux is currently the main development platform.

Windows and macOS support is planned.

## License

To be determined.
