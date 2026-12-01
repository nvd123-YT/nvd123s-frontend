# Architecture

## Design principle

The frontend owns the user experience and the game library. Emulation is provided by isolated engines behind stable adapters. Do not couple game-library records or UI code to one emulator's internal APIs.

## Runtime layers

1. **Desktop shell** — Qt Widgets windowing, navigation, dialogs, and controller-friendly actions.
2. **Application services** — library scanning, metadata, artwork cache, settings, input profiles, and save management.
3. **Engine registry** — reads engine manifests and matches a system to an engine.
4. **Runtime adapters**:
   - Libretro host for cores that implement the Libretro API.
   - Standalone process adapter for emulators with stable command-line launch support.
   - Dedicated adapters for engines that need special launch/install flows (for example PS3 and Switch).
5. **Platform packaging** — places redistributable engine builds under the application bundle and preserves each engine's license/source materials.

## Library data

SQLite stores stable game IDs, display titles, system IDs, absolute paths, and import timestamps. Paths are unique so rescanning a folder does not create duplicate entries. The next database migrations will add alternate regions/editions, metadata IDs, artwork, installed updates/DLC, play history, and per-game overrides.

## Engine manifest

The resources/engines.json file is the declarative registry. Each engine describes:

- Stable engine ID and display name.
- Supported system IDs.
- Executable name and argument template.
- Integration status (planned or ready).
- License identifier and human-readable implementation notes.

Executable resolution checks a user-configured path, the app's bundled emulators/<engine-id> directory, then the operating-system PATH. Bundled builds must use platform-appropriate executable names and include required shared libraries and assets.

The current manifest is intentionally honest about incomplete integrations. The Switch system is visible and its backend slot is registered, but a Switch engine is not enabled until the exact upstream and command-line/API integration have been validated on all desktop targets.

## System catalogue

System IDs are stable machine identifiers; display names and extension heuristics are presentation/import metadata. Ambiguous disc extensions (.iso, .chd, .cue, .bin) are not guessed unless the folder path supplies a recognizable platform hint. The scanner should prefer a manual system override to silently classifying a game incorrectly.

## Future modules

- Metadata providers with cached, provider-independent records.
- Artwork and screenshot cache with attribution/source metadata.
- Controller manager and per-system profiles.
- Save-game backup and state indexing.
- Per-game emulator selection and overrides.
- Firmware/BIOS readiness checks without distributing proprietary files.
- Update channels and platform-specific package manifests.
