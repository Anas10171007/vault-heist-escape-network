# Vault Heist: The Escape Network
Phase 2 (graph algorithms). C++17, SFML 3.0.0, CMake, MinGW.

## Build

Run from the repository root. Everything CMake writes stays in `build/`, which
is git-ignored:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DFETCHCONTENT_SOURCE_DIR_SFML=C:/Users/anaszahid/Desktop/sfml-test/build/_deps/sfml-src -DFETCHCONTENT_SOURCE_DIR_FREETYPE=C:/Users/anaszahid/Desktop/sfml-test/build/_deps/freetype-src
cmake --build build
```

The two `FETCHCONTENT_SOURCE_DIR_*` paths are machine-specific: each person
substitutes their own local SFML 3.0.0 and FreeType source checkouts.
