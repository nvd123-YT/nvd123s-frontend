# Development

## Requirements

- CMake 3.24 or newer
- C++20 compiler
- Qt 6.6 or newer with Widgets and Sql
- Qt Test (for tests)

## Build

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
~~~

## Run

- macOS/Linux: ./build/nvd-frontend
- Windows: build/Debug/nvd-frontend.exe or the matching configuration folder

## Current functionality

- Native Qt desktop shell.
- SQLite-backed library database.
- Recursive folder scanning for the first set of cartridge/disc formats.
- Nintendo Switch system detection for NSP, XCI, NSZ, XCZ, and NRO files.
- Engine registry with executable-path overrides.
- Process-launch adapters for selected standalone engines.

## Known limitations

- The current commit is the application scaffold, not a complete emulator distribution.
- Emulator binaries and Libretro cores are not bundled yet.
- RetroArch's in-process Libretro host is planned; its manifest entry is not launchable yet.
- Nintendo Switch appears in the system catalogue, but the Switch emulator package and launch adapter are not enabled until upstream/platform/CLI validation is complete.
- Disc detection is conservative. Files with ambiguous extensions should be imported with a folder name containing the system or with a future manual system override.
- Game scraping, artwork, controller mapping, save-state management, and update management are subsequent milestones.

## CI

The GitHub Actions workflow builds and runs the system-catalogue tests on Linux, macOS, and Windows.
