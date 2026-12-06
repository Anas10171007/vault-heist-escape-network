# Contract (0.5)

## Numbers
- Vertex ids 0..V-1, edge ids 0..E-1, -1 means none.
- Limits: 16 vertices, 32 edges, INF = 1000000000 (never add to INF), NO_EDGE = -2000000000.
- Visual states for vertices and edges: 0 NORMAL, 1 CURRENT, 2 FRONTIER, 3 VISITED, 4 ACCEPTED, 5 REJECTED. Theme and VisState must agree (checked by static_assert in src/gui/core/ContractCheck.cpp).
- Panel: 4 sections, 24 lines each, 6 choice buttons.

## Rules
- The GUI reads LevelView only. It never includes Graph.h, AlgoApi.h or Validator.h.
- Algorithms take a Graph and parameters and return an error code, a result struct and a Trace. Error codes: 0 OK, 1 bad input, 2 negative weight, 3 no path.
- The Validator includes AlgoApi.h for the result structs only and never calls an algorithm.
- State panel data (queue, stack, distances, flows) is built by Mission from the Trace into LevelView sections (D14).
- Panel text uses only letters, digits, space and + - : / . , ( ) > (for example "2>5: 3/7").
- Undirected edge: in both endpoints' adjacency lists under one edge id. Directed edge: only at its source. Neighbours come in edge-insertion order.
- Kruskal: the weights array given to the sort is indexed by edge id and has E entries.
- copyWithout(skipVertex, skipEdge): all vertex ids are kept. The skipped vertex stays as an isolated vertex with its edges removed, the skipped edge is removed, remaining edges are renumbered. Callers subtract the isolated vertex when recounting components.
- Trace holds up to 2000 steps and is about 100 KB: keep it as a member, never as several stack locals.
- Additive changes (6 Dec): `MissionBase::hint()` (used by campaign missions) returns a model-derived next move and costs one mistake; the `Mission` interface keeps a no-cost default fallback. `LevelView.complexity` carries the one-line complexity note to the result screen. Both are additions, not changes to existing signatures.
- After sign-off, public signatures change only by agreement; adding new ones is free.

## Sign-off
Anas: signed off 6 Dec 2026 for the additive hint() and complexity field.
Arslan: signed off 5 Dec 2026. Fits our screens: LevelView-only GUI, Theme states 0..5, panel limits, allowed characters. No issues.