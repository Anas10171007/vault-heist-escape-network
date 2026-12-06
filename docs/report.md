# Vault Heist: The Escape Network

Anas (25I-3062) and Arslan (25I-3101). Data Structures, Deliverable 2.

The program is a ten-mission campaign on fixed graphs. Each mission shows one algorithm’s state and asks the player to make the next legal choice. This report covers the architecture, the graph representation, the algorithm approach and complexity, the scoring and screens, the tests and evidence, and the limitations.

## 1. Architecture

The build is split at a contract boundary. `escapecore` holds `src/graph`, `src/algo`, `src/validate`, `src/game` and `src/util`, and links with no SFML. `escapegui` holds `src/gui`. It reads a `LevelView` from the mission and never includes a graph, algorithm or validator header. `src/main.cpp` registers the menu, instructions, campaign map, level screen, result screen and graph sandbox, and connects them to `MissionFactory` and `LevelManager`.

An algorithm takes a `Graph` and parameters and returns an error code, a result struct and a `Trace` of plain steps (`INIT`, `RELAX`, `ENQUEUE`, `DEQUEUE`, `EDGE_ACCEPT`, `EDGE_REJECT`, `AUGMENT`, and so on). A mission runs that model, handles clicks, fills the panel sections and calls `Validator::checkX` when the player finishes. The validator is read-only: it never calls an algorithm. It checks invariants and, where the level file stores one, the expected answer.

## 2. Graph representation

`Graph` stores `Vertex {id, label, x, y}` and `Edge {id, from, to, weight, capacity, directed, heat}`. Vertex ids run `0..V-1` and edge ids run `0..E-1`. `-1` means none. Campaign graphs are capped at `MAX_V = 16` and `MAX_E = 32`. Absent distances use `INF = 1000000000`.

An undirected edge is stored once and appears in both endpoints’ adjacency lists. A directed edge appears only at its source. Neighbours come out in insertion order, and ties break toward the smaller id, so every trace is reproducible. The same graph can be read as an adjacency list (`adjCount`, `adjEdge`, `other`), a matrix (`toMatrix`, with `NO_EDGE` for a missing edge) or an edge list (`toEdgeList`). `copyWithout` keeps vertex ids, isolates a skipped vertex and renumbers the remaining edges. The bridge and articulation validator uses that copy to remove an edge or vertex and recount components. Coordinates are fixed in the level JSON. The program does not compute a layout at run time.

## 3. Algorithms and complexity

Every bound below assumes an adjacency-list graph. `V` is the number of vertices and `E` is the number of edges. Dijkstra and Prim use a binary heap. Invalid input returns `ERR_BAD_INPUT` and does not crash. The model’s witness is deterministic: other topological orders and colourings can be valid, and the level files and evidence use this witness.

| Algorithm | Approach | Complexity |
|---|---|---|
| BFS / DFS | Queue or stack traversal with parent and distance. BFS distance is the edge-layer count. DFS is iterative, with a recursive cross-check. | `O(V + E)` |
| Components and cycle | Flood fill for components. Cycle search skips only the parent edge id, so a parallel edge counts as a cycle, and returns the closing edge. | `O(V + E)` |
| Dijkstra | Binary min-heap with lazy deletion: settle a vertex, then relax its edges. Any negative weight is rejected. `INF` is never added to. | `O((V + E) log V)` |
| Bellman–Ford | Up to `V - 1` in-place passes, then one detection pass. A negative cycle is reported only when it is reachable from the source. Weights are never rewritten. | `O(VE)` |
| Kahn | In-degree table. Vertices of in-degree 0 are seeded in ascending id order. A leftover set means the digraph has a cycle. | `O(V + E)` |
| Bipartite | BFS two-colouring from every uncoloured component. The first same-colour edge is the conflict witness. | `O(V + E)` |
| Kruskal | Stable merge sort of edge ids by nondecreasing weight, then Union-Find with path compression and union by size. An edge whose ends already share a root is rejected. | `O(E log E)` |
| Prim | Grow a tree from a start vertex with a binary min-heap keyed by weight, ties by smaller edge id. Stale heap entries are skipped. A new tree starts at the lowest unvisited vertex, so a disconnected graph yields a forest. | `O(E log V)` |
| Bridges and articulation points | One DFS records discovery time and low-link. An edge `(u, v)` is a bridge when `low[v] > disc[u]`. A non-root is a cut vertex when a child has `low[child] ≥ disc[u]`. A root is a cut vertex when it has two or more DFS children. | `O(V + E)` |
| Edmonds–Karp | BFS on residual arcs with capacity greater than 0, then augment by the bottleneck. Each input edge has a reverse residual. The min-cut is the forward edges that leave the residual source side. Undirected input is rejected. | `O(VE²)` |

On a disconnected undirected graph, Kruskal and Prim return a minimum spanning forest: `edgeCount = V - C`, `connected = false`. On every family-B test graph, including disconnected ones, the two totals match. Route heat is separate from algorithm weight. Bellman–Ford gameplay heat comes from a non-negative per-edge `heat` field.

## 4. Missions, scoring and screens

| Level | Mission | What the player does |
|---|---|---|
| 1.1 Map the City | Graph questions | Answer degree, neighbour and edge questions taken from the graph |
| 1.2 Scout the Districts | BFS, DFS, components, cycle | Click the queue front, the next stack discovery, one district in each component, then the count, then the cycle edge |
| 2.1 Find the Route | Dijkstra | Build the source-to-target route |
| 2.2 Toll Trap | Bellman–Ford | Relax or advance a pass, mark the reference path, then a reachable negative-cycle vertex |
| 3.1 Build the Tunnel | Kruskal | Accept or reject edges in weight order |
| 3.2 Power the District | Prim | Click the cheapest edge that reaches a new vertex |
| 4.1 Schedule the Heist | Kahn | Click any in-degree-0 vertex, then Impossible when none remain |
| 4.2 Crew Assignment | Bipartite | Click once for group A and twice for group B |
| 5.1 Find the Weak Point | Bridges, then articulation points | Mark the bridges, then the cut vertices |
| 5.2 Escape Capacity | Edmonds–Karp | Click a shortest residual path, then the min-cut edges |

`ScoreManager` has two modes. Route capacity is `(3 * reference + 1) / 2 + 2`, which is `ceil(1.5 * reference) + 2`. A mistake on a route level also adds one heat penalty. Three stars require cost at most the reference and zero mistakes. Two stars require `4 * cost ≤ 5 * reference` and at most one mistake. A valid route that is still inside the heat budget scores one star. Selection levels ignore heat: three, two or one star for zero, one, or more mistakes inside the budget. An invalid result, or a result past the budget, scores zero. Multi-stage missions keep the mistake count across stages.

The level screen draws the graph, the heat or mistake indicator, Run, Step, Restart and Hint, and a four-section state panel. Hint reads the next model move and costs one mistake. Run and Step play the model’s own moves. The result screen shows stars, the reference answer, a one-line complexity note and a short explanation. Colour is paired with a label: current, frontier, visited, accepted and rejected are distinct states, and accepted or rejected edges also carry a mark in the panel.

## 5. Testing and evidence

Hand-worked cases cover connected, disconnected and single-vertex traversals; cyclic and multi-component graphs; Dijkstra ties, an unreachable vertex, a zero-weight edge and negative-weight rejection; Bellman–Ford with a negative edge, a reachable negative cycle and an unreachable one; several topological orders and a directed cycle; bipartite trees, even cycles, odd cycles and disconnected graphs; Kruskal and Prim on a connected graph, equal weights and a forest; bridges on a path, a cycle and a graph with cuts; flow on a multi-path network, a zero-capacity edge and an antiparallel pair. Deliberately wrong results, such as a cycle inside an MST, a missing bridge, an over-capacity flow or a wrong cut, are rejected by the validator. Missions are also checked for completion, failure, restart, and Step versus Run.

`tests/TEST_REPORT.md` is generated by `TestRunner`. Each row stores the suite, the case, the input, the expected value, the actual value and PASS or FAIL. The current file records **2000 checks, 2000 passed, 0 failed**. The table holds 2000 rows, so 73 later checks are reported as overflow and are not written into the file. `tests/random/test_random.cpp` adds 200 seeded graphs. Each seed checks BFS layers against unit-weight Dijkstra, Dijkstra against Bellman–Ford on non-negative weights, Kruskal against Prim, Kahn against the topological validator, bipartite colouring against an independent colouring, and component counts against a flood fill. The seed is in the case name, so a failure can be replayed.

`tools/evidence_a.cpp` and `tools/evidence_b.cpp` call the real algorithms and the real validator. They write `docs/evidence/A-bfs.txt`, `A-dfs.txt`, `A-components-cycle.txt`, `A-dijkstra.txt`, `A-bellman-ford.txt`, `A-kahn.txt`, `A-bipartite.txt`, `B-kruskal.txt`, `B-prim.txt`, `B-bridges.txt` and `B-edmonds-karp.txt`. Each file has four parts: the initial graph and parameters, the state after every step, the final output, and the validator verdict. The files are generated, not edited by hand.

On the Kruskal sample the accepted edges are `1,2,5,3`, the total weight is `11`, and `checkMst` returns true. Prim from vertex `0` accepts `1,2,3,5` with the same total. The bridge sample is a triangle plus a tail: bridges `3,4`, articulation points `2,3`. The flow sample uses source `0` and sink `3`, augments three times, reaches `maxFlow = 5`, and reports cut edges `0,1`, with flow equal to the cut capacity. Residuals after each augmentation are in the file. Screenshots of the menu, map, instructions, results and level screens are in `docs/shots/`.

## 6. Limitations

The brief does not require zoom, pan, drag-to-create edges, force-directed layout, undo, a replay scrubber or a benchmark suite, and those are absent. There is no full event log: the trace is a list of algorithm steps. The campaign map unlocks every implemented level at startup, and stars are written to `data/save`. A graph sandbox is available from the main menu for graphs outside the ten campaign levels. The written test table stops at 2000 rows, so the overflow checks appear only in the console log of a test run.
