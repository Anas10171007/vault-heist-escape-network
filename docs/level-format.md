# Level file format (0.8)

One file per act: data/levels/act1.json ... act5.json. Each file is {"levels": [ ... ]}. Run the game from the repo root, because paths are relative.

## Level
| Field | Required | Meaning |
|---|---|---|
| act, level | yes | numbers used to find the level |
| title, mission | yes | text shown to the player |
| scoreMode | yes | "route" or "selection" |
| mistakeBudget | no (3) | selection mode: mistakes allowed before failing; route mode: each mistake adds mistakePenalty heat instead, and failure is by heat capacity |
| mistakePenalty | no (1) | heat added per mistake in route mode |
| stages | yes | 1 to 4 stages |

## Stage
| Field | Required | Meaning |
|---|---|---|
| prompt | no | text for this stage |
| source, target, start | no (-1) | vertex ids, -1 = none |
| graph.vertices | yes | up to 16 of {label, x, y} |
| graph.edges | yes | up to 32 of {from, to, weight (1), capacity (0), directed (false), heat} |
| expected | yes | object; value is the reference answer; text and list are optional (default "" / empty list) |

- heat defaults to the absolute weight, minimum 1. Algorithms never see heat.
- Route levels: expected.value is the reference cost (Bellman-Ford: the reference route's total heat). Heat capacity = ceil(1.5 x value) + 2.
- Text may only use letters, digits, space and + - : / . , ( ) > (no question marks, quotes or apostrophes).
- Unknown fields are ignored. Missing required fields give an error message, never a crash.
- To add a level to the existing 5x2 campaign: copy a level object, change act, level, graph and expected, save. A new slot or mission type also needs a case in `src/game/MissionFactory.cpp`, a mission class under `src/game/missions/`, and updates to the 10-slot campaign structures in `src/gui/screens/Screen.h`, `src/gui/screens/MapScreen.cpp`, `src/game/ProgressSave.*` and `src/main.cpp`.