# Vault Heist: The Escape Network

Phase 2 (graph algorithms). Team: Anas (25I-3062), Arslan (25I-3101).  
Stack: C++17, SFML 3.0.0, CMake, MinGW on Windows.

## Setup

You need:

- CMake 3.16 or newer (CMake 4.x needs the policy line below)
- MinGW g++ (MSYS2 UCRT64 works)
- A local copy of the SFML 3.0.0 and FreeType sources (same offline layout as Phase 1)

Everything CMake writes stays under `build/`, which is git-ignored.

## Build

From the repository root, set the two `FETCHCONTENT_SOURCE_DIR_*` paths to **your** machine, then configure and build.

PowerShell example (Ninja):

```powershell
$env:CMAKE_POLICY_VERSION_MINIMUM = "3.5"
cmake -S . -B build -G Ninja `
  -DFETCHCONTENT_SOURCE_DIR_SFML=C:/path/to/sfml-src `
  -DFETCHCONTENT_SOURCE_DIR_FREETYPE=C:/path/to/freetype-src
cmake --build build
```

MinGW Makefiles also work if you prefer `-G "MinGW Makefiles"` and `cmake --build build`.

`CMAKE_POLICY_VERSION_MINIMUM=3.5` is required on CMake 4 when the bundled FreeType CMakeLists still asks for an older minimum.

Binaries land in `build/bin/`.

## Run

From the repository root (fonts and level JSON are loaded with relative paths):

```powershell
.\build\bin\escape.exe
.\build\bin\tests.exe
.\build\bin\graphdemo.exe
```

`escape.exe` currently opens on the level screen (level 1.1). Menu, map, instructions and result screens are built and have their own demos; they are not wired into `main.cpp` yet.

Screen demos (optional):

```powershell
.\build\bin\statepaneldemo.exe
.\build\bin\resultdemo.exe
.\build\bin\menudemo.exe
.\build\bin\instructionsdemo.exe
.\build\bin\mapdemo.exe
.\build\bin\backgrounddemo.exe
```

Esc closes most demos. `tests.exe` must print `all passed`.

## Controls (level screen)

- Run / Step / Restart: on-screen buttons
- Click vertices, edges or choice buttons when the mission asks
- Speed: on-screen - / +
- Menu button: leaves the level (back target set by the host)
- Esc: same as Menu when playing

Exact heat and star rules are listed on the Instructions screen.

## Project structure

```
src/algo/       graph algorithms (GUI-free)
src/graph/      Graph
src/validate/   independent checks
src/game/       ScoreManager, MissionBase, LevelManager, missions
src/gui/        Theme, renderer, screens, StatePanel
src/util/       DynArray helpers, JSON, Union-Find, sort, MinHeap
data/levels/    act JSON files
assets/fonts/   Silkscreen
demos/          small GUI demos
docs/           contract, theme, level format, evidence
tests/          unit tests and generated TEST_REPORT.md
tools/          evidence_a / evidence_b generators
```

Model code (`escapecore`) links with no SFML. GUI code is `escapegui`.

## Adding a level

Level files live under `data/levels/`. Format notes: `docs/level-format.md`.  
New missions also need a factory entry in `src/game/MissionFactory.cpp` and a mission class under `src/game/missions/`.

## Docs worth reading

- `docs/contract.md` — shared interfaces
- `docs/theme.md` — Pixel Maze look
- `docs/evidence/` — four-part algorithm execution records
