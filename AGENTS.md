
# UDSH Development Guidelines

## Project scope

UDSH stands for Universal DualSense Haptics.

The project focuses on Sony DualSense controllers. Universality refers to compatibility across games and operating systems, not across controller manufacturers.

## Development environment

- C++23
- CMake
- Ninja
- Qt 6 Widgets
- Linux as the primary development platform

Windows and macOS support is planned.

## Architecture

- Library/ contains the public API and internal implementation.
- App/ contains the official Qt application.
- Tests/ contains automated and integration tests.
- Examples/ contains developer examples.
- Docs/ contains project documentation.

The application must use the library instead of duplicating its implementation.

## Development rules

- Keep public headers separate from internal implementation.
- Avoid unnecessary dependencies and abstractions.
- Keep platform-specific code out of the public API.
- Do not assume that all hardware features are accessible.
- Prefer modern C++ and RAII.
- Preserve existing functionality.
- Keep changes focused on the requested task.
- Do not change the project version without approval.
- Do not introduce support for other controller manufacturers.

## Build and testing

```bash
cmake -S . -B build -G Ninja -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

Report any build or test failures.

Do not claim that untested functionality works.

## Git workflow

- Use GitHub Flow.
- Keep main stable.
- Use separate branches for development.
- Write concise commit messages in English.
- Review changes before committing.
- Do not force-push or merge pull requests without approval.
- Keep the repository private.

## Learning

The maintainer is learning C++ and software engineering while developing UDSH.

Explain technical decisions and their trade-offs when requested. Prefer incremental changes over large rewrites.

When asked for guidance, do not implement the entire solution unless explicitly requested.

Do not modify files during analysis-only tasks.
