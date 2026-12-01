# Emulator and content distribution policy

## Game content and console files

This repository does not contain commercial game images, BIOS files, console firmware, title keys, or encryption keys. The application must not scrape or download those files. Users are responsible for supplying files from sources they are legally entitled to use.

## Bundled engine checklist

Before an emulator/core is included in an installer, the integration must pass all of these checks:

1. Verify the upstream repository and release channel from the project's maintainers.
2. Verify that the chosen version has supported builds for macOS, Windows, and Linux (or clearly mark unsupported targets).
3. Review the complete license and every third-party dependency's license.
4. Include required license texts, copyright notices, and attribution.
5. Provide corresponding source code or another compliant source offer when required by the license.
6. Verify whether static/dynamic linking or binary redistribution changes compliance obligations.
7. Validate executable invocation, data paths, graphics requirements, and save locations.
8. Keep each engine replaceable and independently updateable.

## Nintendo Switch backend

Nintendo Switch support uses a dedicated-engine integration, not a generic retro core. Before selecting a package, verify the current upstream repository, maintainers, latest release, supported desktop platforms, command-line launch behavior, licensing, source availability, and any applicable distribution restrictions. Do not bundle keys, firmware, or games. The system catalogue may recognize Switch game file extensions while the engine is still marked planned.

## GPL and other copyleft engines

A permissive frontend license does not waive the license of a bundled emulator. Each engine must remain a separable package with its own notices and compliance materials. Do not claim a proprietary or permissively licensed combined distribution without a legal review of the actual integration model.
