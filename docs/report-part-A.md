# Report part A — graph core, family A algorithms and validator

Anas (25I-3062). This half covers the graph model, the seven family A algorithms, their validator, the mission/scoring layer and the tests. Part B covers Arslan's algorithms and the GUI platform.

## 1. Architecture

The program is split at a contract boundary. `escapecore` contains `src/graph`, `src/algo`, `src/validate`, `src/game` and `src/util` and links with **no SFML**. `escapegui` contains only `src/gui` and reads `LevelView` from the mission layer; it never includes an algorithm, graph or validator header. `src/main.cpp` wires the screens, `MissionFactory` and `LevelManager` together.

An algorithm takes a `Graph` plus parameters and returns an error code, a result struct and a `Trace` of simple `Step`s (`INIT`, `RELAX`, `ENQUEUE`, `DEQUEUE`, `COLOR`, `CONFLICT`, …). There is no event log. A mission runs the model, drives the interaction, builds the panel sections in `LevelView` and calls the matching `Validator::checkX` when it finishes. The GUI only draws that view and routes clicks back to the mission. The validator never calls an algorithm and checks the result against invariants plus the expected answer stored in the level file.

## 2. Graph representation

`Graph` stores `Vertex {id, label, x, y}` and `Edge {id, from, to, weight, capacity, directed, heat}`. Vertex ids are `0..V-1`, edge ids `0..E-1`, `-1` means none, `MAX_V = 16`, `MAX_E = 32`, `INF = 1000000000`. An undirected edge appears in both endpoints' adjacency lists under one id; a directed edge only at its source. Neighbours come out in edge-insertion order and ties are broken by smaller id, so every trace is reproducible.

The same graph is readable three ways: adjacency list (`adjCount`, `adjEdge`, `other`), matrix (`toMatrix`, with `NO_EDGE` for absent edges) and edge list (`toEdgeList`). `copyWithout(vertex, edge)` keeps all vertex ids, isolates the skipped vertex and renumbers the remaining edges; the validators use it for remove-and-recount checks. Coordinates are fixed in the level JSON, so no layout is computed at run time (no zoom, pan or force layout).

## 3. Family A algorithms and complexity

All complexities assume adjacency lists; the heap assumption is stated where relevant. Every algorithm returns `ERR_BAD_INPUT` for invalid input and never crashes.

| Algorithm | Approach | Complexity |
|---|---|---|
| BFS / DFS | Queue / stack traversal, parent and distance (edge layers for BFS); iterative DFS plus a recursive cross-check | `O(V + E)` |
| Components and undirected cycle | Flood fill; DFS that skips only the parent **edge id**, so parallel edges count as a cycle; returns a closing-edge witness | `O(V + E)` |
| Dijkstra | Binary min-heap with lazy deletion; `SETTLE` then `RELAX`; rejects any negative weight; `INF` is never added to | `O((V + E) log V)`, binary heap |
| Bellman-Ford | Up to `V-1` in-place edge passes with early exit, then one detection pass for a **source-reachable** negative cycle; weights are never modified and unreachable cycles are ignored | `O(VE)` |
| Kahn | In-degree table, zero-in-degree seeds in ascending id order, `DEQUEUE` and decrement steps; reports `hasCycle` plus leftover vertices when the order is incomplete | `O(V + E)` |
| Bipartite | BFS two-colouring from every uncoloured component; first same-colour edge gives the conflict witness and an odd-cycle path | `O(V + E)` |

Other valid topological orders and colourings exist; the model's witness is the deterministic one used by the level files and evidence. Route heat is separate from algorithm weight: Bellman-Ford gameplay heat comes from a non-negative per-edge `heat` field, never from the signed weight.

## 4. Validator, scoring and missions

`Validator::checkTraversal`, `checkComponents`, `checkCycle`, `checkShortestPath`, `checkTopo` and `checkBipartite` are read-only checks implemented in `src/validate/CheckPaths.cpp`. They verify parent edges, distance inequalities, topological edge order and colour/witness invariants, and are called both by unit tests and by each mission at finish. Because some validator branches are intentionally permissive, missions 2.2, 4.1 and 4.2 add explicit model-based checks of the negative-cycle vertex, the leftover set and the conflict edge.

`ScoreManager` implements the two scoring modes. ROUTE capacity is `(3 * reference + 1) / 2 + 2`, i.e. `ceil(1.5 * reference) + 2`, and is used only for route levels with non-negative heat; mistakes add one penalty of heat. SELECTION levels have no numeric score: stars depend only on correctness and mistakes (3 / 2 / 1 for 0 / 1 / more mistakes inside the budget). `MissionBase` owns the trace stepper, stage switching, heat, mistakes and result text; each mission overrides only its own interaction, panels, validation and explanation. Hints come from the model through `Mission::hint()`, cost one mistake and are exposed by the Hint button or H key. Each result shows a one-line complexity note with its assumption.

## 5. Testing and evidence

The hand-worked cases from brief section 7 cover connected/disconnected/single-vertex traversals, multi-component and cyclic graphs, Dijkstra ties/unreachable/zero-weight/negative rejection, Bellman-Ford negative edge plus reachable and unreachable negative cycles, several valid topological orders plus a cycle, bipartite tree/even/odd/disconnected graphs, ScoreManager star tiers, mission completion/failure/restart and step-versus-run parity. Every case records input, expected and actual through `TestRunner`; `tests/TEST_REPORT.md` is generated, never hand-edited, and currently reports **1869 checks, all passing**.

`tests/random/test_random.cpp` adds 200 seeded graphs using a test-local deterministic generator. Each seed checks BFS layers against unit-weight Dijkstra, Dijkstra against Bellman-Ford on non-negative weights, Kruskal against Prim, Kahn against the topological validator, bipartite against an independent two-colouring (including an odd-cycle case), and component counts against a flood fill. The seed is printed in every case name so a failure can be replayed.

`tools/evidence_a.cpp` produces one four-part file per family A algorithm in `docs/evidence/`: `A-bfs.txt`, `A-dfs.txt`, `A-components-cycle.txt`, `A-dijkstra.txt`, `A-bellman-ford.txt`, `A-kahn.txt`, `A-bipartite.txt`. Each contains the initial graph and parameters, the state after every step, the final output and the validator verdict, all produced by calling the real algorithms and validator. Gameplay screenshots live in `docs/shots/` with the `levelA.B-start/mid/result.png` naming from `docs/report-outline.md`.

## 6. Limitations

Not built because the brief does not require them: zoom, pan, drag-to-create edges, force-directed layout, full event-sourcing, undo, replay scrubber, graph sandbox, benchmark suite and progress save (file saving). The campaign map unlocks every implemented level at start-up rather than strictly sequentially. Choice labels can overflow their fixed-width buttons, and the result explanation box wraps narrowly; neither affects correctness.
