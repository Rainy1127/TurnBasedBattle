# Turn Based Battle

A personal C++ project: the battle system of a turn-based RPG, running in the console.

## Features

- Turn order based on initiative.
- Action points: a fighter keeps using abilities while they have enough points.
- Abilities are loaded from `data/abilities.json`, not written in code.
- Two status effects: burn (damage at the start of each turn) and stun (fewer action points).
- Enemy AI chooses abilities by rules (damage after defense, then effect, then cost), not randomly.
- Unit tests with Catch2.
- Memory checks with AddressSanitizer.

## Design

All battle rules and the reasons behind them are in the [design document](docs/Design.md).

## How to build

Requirements: Windows and Visual Studio with "Desktop development with C++", "C++ CMake tools for Windows" and "MSVC AddressSanitizer".

1. Open the folder in Visual Studio (File → Open → Folder).
2. Select the `x64 Debug` preset.
3. Build → Build All. The first build downloads Catch2 and nlohmann/json.
4. Run `TurnBasedBattle.exe` for the battle, or `Tests.exe` for the unit tests.

## Status

All planned features are done. Open design questions are listed at the end of the design document.