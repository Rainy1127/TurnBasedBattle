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

## How I used AI

I used Claude (Anthropic) as a tutor, not as a code generator.

**My rule:** I only commit code that I can explain line by line.

**What the AI did**

- Explained files and tools that were new to me: the CMake files Visual Studio generated, CMake presets, Catch2, nlohmann/json and AddressSanitizer.
- Wrote the extra CMake lines for these tools. I went through them line by line before committing.
- Asked me questions about the battle design. The decisions in the design document are mine.
- Helped me split the enemy ability choice into clear steps: enough action points, damage after defense, effect, cost.
- Showed short examples when I was stuck, for example the loop that loads abilities from JSON. I completed them myself.
- Translated the design document and this README into English.

**What I did**

- Wrote the battle code: fighters, abilities, effects, turn order, enemy AI and the unit tests.

**When the AI was wrong**

- On the first day its instruction for cleaning up `CMakeLists.txt` was unclear, and I also removed the line that sets the C++ standard. We found it and added it back.
- It suggested brace initialization when parsing JSON. With nlohmann/json this can create an array with one element instead of the parsed data. It corrected this before I used it.

**Bugs found by checks**

- Unit tests showed that an ability without an effect burned the target by default, because `burn` was the first value of the enum. I moved `none` to the first place.
- Comparing the battle output with numbers calculated by hand showed that a dead zombie still attacked.
- A condition like `ap >= (a || b)` compared the action points with 1, not with the costs.

**What I learned**

- How CMake, a test library, a JSON library and AddressSanitizer fit into a C++ project.
- Tests are necessary. I often copied a line and forgot to change a name or a function, and only tests or careful output checks found it.

## Status

All planned features are done. Open design questions are listed at the end of the design document.