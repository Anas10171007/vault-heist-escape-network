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

`escape.exe` opens on the main menu. Start campaign opens the 5-act map with all ten levels: 1.1 Map the City, 1.2 Four Small Questions, 2.1 Find the Route, 2.2 Toll Trap, 3.1 Build the Tunnel, 3.2 Power the District, 4.1 Schedule the Heist, 4.2 Crew Assignment, 5.1 Find the Weak Point, 5.2 Escape Capacity. The level and result screens are wired into `main.cpp`; `resultdemo.exe` demos the result screen, `graphdemo.exe` the graph renderer and `statepaneldemo.exe` the state panel. There is no standalone level-screen demo; use `escape.exe --screenshot-dir <dir>` to capture level screens.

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

- Run / Step / Restart: on-screen buttons (Run animates the model moves, Step advances one)
- Click vertices, edges or choice buttons when the mission asks
- Hint: bottom-left button in the level canvas, or press H; it shows the next model move and costs one mistake (one mistake penalty of heat in route levels)
- Speed: on-screen - / +
- Menu button: leaves the level (back target set by the host)
- Esc: same as Menu when playing

Exact heat and star rules are listed on the Instructions screen. The result screen shows stars, the reference answer, the algorithm complexity with its assumption, and a short explanation.

## Project structure

```
src/algo/       graph algorithms (GUI-free)
src/graph/      Graph
src/validate/   independent checks
src/game/       ScoreManager, MissionBase, LevelManager, missions
src/gui/        Theme, renderer, screens, StatePanel
src/util/       Json parser, Union-Find, merge sort (Dijkstra uses a private local heap)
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
