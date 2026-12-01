# NVD Frontend

A desktop-first, unified game library and emulator frontend for macOS, Windows, and Linux.

> Project status: early foundation. The repository is being built as a native Qt/C++ application with replaceable emulation backends. Emulator engines are added in staged, license-audited packages; this initial scaffold does not claim to ship ROMs, BIOS files, firmware, encryption keys, or emulator binaries.

## Goals

- One polished desktop application for discovering, organizing, and launching games.
- A shared library for retro, arcade, handheld, home-console, and modern-console systems.
- Built-in emulator engines where redistribution and platform support permit it.
- A modular backend model: Libretro cores for compatible systems and dedicated standalone engines for systems that need them.
- First-class support in the system catalogue for Nintendo Switch, in addition to older Nintendo, Sony, Sega, Atari, and arcade platforms.
- Per-game settings, artwork and metadata, controller profiles, save management, and updater support.
- Native packaging for macOS, Windows, and Linux.

## Desktop targets

| Platform | Initial target |
| --- | --- |
| macOS | Apple Silicon and Intel where upstream dependencies permit |
| Windows | x64 |
| Linux | x86_64; ARM64 where dependencies and emulator engines support it |

Android and other mobile platforms are explicitly out of scope for the first desktop milestone.

## Architecture

- **Qt 6 Widgets**: native desktop shell and UI.
- **C++20**: application services and emulator integration.
- **SQLite via Qt SQL**: durable game library, roots, and per-game preferences.
- **Libretro runtime**: common core interface for systems supported by Libretro.
- **Standalone engine adapters**: managed, per-system integration for emulators such as Dolphin, PCSX2, PPSSPP, and a Switch emulator.
- **JSON manifests**: describe engine packages, supported systems, launch capabilities, and licensing metadata.
- **CMake**: cross-platform build and packaging.

The frontend owns the library and user experience. Emulator engines remain isolated behind a stable interface so they can be updated or replaced without rewriting the library.

## Nintendo Switch

Nintendo Switch is part of the initial system catalogue and backend design. Switch emulation requires a dedicated engine, modern graphics support, and user-supplied legally obtained system files where required. The frontend will never download or distribute commercial game content, console firmware, title keys, or encryption keys. The Switch engine package will be selected and packaged only after its current upstream, platform support, redistribution terms, and source-compliance requirements have been reviewed.

## Build prerequisites

- CMake 3.24+
- A C++20 compiler
- Qt 6.6+ modules: Widgets and Sql
- Git

### Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the application:

- macOS/Linux: `./build/nvd-frontend`
- Windows: `build\\Release\\nvd-frontend.exe` (or the configuration-specific output folder)

## Repository layout

```
app/                 Application entry point
include/frontend/    Public application/service headers
src/                 UI, library, system catalogue, and engine services
resources/           Engine manifests and application resources
tests/               Automated tests
docs/                Architecture and development notes
.github/workflows/   Cross-platform CI
```

## Legal and distribution notes

This project is a frontend and emulator integration layer. Users must provide game files and any required BIOS, firmware, or console keys from sources they are legally entitled to use. No copyrighted game images or proprietary console files are included.

Each bundled emulator/core must retain its required license notices and corresponding source-code/compliance materials. Strong-copyleft components (for example, GPL-licensed emulator engines) must be distributed in a way that satisfies their licenses. See [docs/EMULATOR_POLICY.md](docs/EMULATOR_POLICY.md).

## Roadmap

1. Native desktop shell, system catalogue, folder import, and SQLite game library.
2. Engine registry, process adapters, and a working Libretro core host.
3. Metadata and artwork providers, controller profiles, and save organization.
4. Bundle and validate emulator engines per platform, including a Switch backend after licensing and upstream review.
5. Native installers, update channels, and broader compatibility tests.

## Development

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).
