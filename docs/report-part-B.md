# Report Part B — Spanning Trees, Cuts and Flow

Arslan (25I-3101). This half covers Kruskal, Prim, bridges and articulation points, and Edmonds–Karp. Part A (architecture, graph representation, family A algorithms) is written separately and then joined into one 4–6 page report.

Assumptions used for every complexity claim below: the graph is stored as an adjacency list, `V` is the number of vertices, and `E` is the number of edges. Dijkstra and Prim use a binary heap. Campaign graphs are small and fixed (`V ≤ 16`, `E ≤ 32`).

## 1. Kruskal and Union-Find

**Problem.** Build a minimum spanning tree (or forest) of an undirected weighted graph.

**Approach.** Sort all edge ids by nondecreasing weight with our stable merge sort. Process edges in that order. For each edge, Union-Find asks whether its endpoints are already in the same component. If they are different, `unite` joins them and the edge is accepted; if they are the same, the edge would close a cycle and is rejected. Equal weights keep input order so the trace is reproducible.

**Disconnected graphs.** Kruskal naturally returns a minimum spanning forest: one tree per component, `edgeCount = V − C`, `connected = false`, `components = C`. Campaign missions 3.1 and 3.2 use connected graphs; the forest case is covered in unit tests.

**Complexity.** Sorting dominates: `O(E log E)`. Each Union-Find operation is nearly constant with path compression and union by size. Overall `O(E log E)` with an adjacency-list graph.

**Evidence.** `docs/evidence/B-kruskal.txt` on a 5-vertex sample: accepted edges `1,2,5,3`, total weight `11`, `checkMst` verdict true. Intermediate steps show `EDGE_ACCEPT`, `UNION`, `EDGE_REJECT` and `DONE`.

## 2. Prim (binary heap)

**Problem.** Same MST / forest goal, grown from a start vertex.

**Approach.** Start at a chosen vertex. Push its incident edges into a binary min-heap keyed by weight (ties by smaller edge id). Repeatedly pop the cheapest edge that reaches a new vertex, accept it, and push that vertex’s unused edges. Stale heap entries that point into the tree are rejected. If the heap empties while vertices remain, restart from the lowest unvisited vertex so the result is a spanning forest comparable to Kruskal.

**Complexity.** With a binary heap and adjacency lists the bound is `O(E log V)`. Lazy decrease-key is done by pushing a new entry and skipping stale ones when they are popped.

**Match with Kruskal.** On every test graph, including disconnected ones, Prim’s total weight equals Kruskal’s. Evidence sample: `docs/evidence/B-prim.txt`, start `0`, edges `1,2,3,5`, total `11`, same as Kruskal, `checkMst` true.

## 3. Bridges and articulation points

**Problem.** In an undirected graph, find edges whose removal increases the number of connected components (bridges) and vertices whose removal does the same (articulation points).

**Approach.** DFS with discovery time `disc[v]` and low-link `low[v]`. Skip only the parent edge by edge id (so parallel edges count correctly). An edge `(u, v)` is a bridge when `low[v] > disc[u]`. A non-root vertex `u` is an articulation point when some child satisfies `low[child] ≥ disc[u]`; a DFS root is an articulation point when it has two or more children. Disconnected graphs start a DFS in every component.

**Complexity.** One DFS pass: `O(V + E)` on an adjacency list.

**Evidence.** `docs/evidence/B-bridges.txt`: triangle plus a tail. Bridges `3,4`, articulation points `2,3`. Validator `checkBridges` rebuilds the graph with `copyWithout` and recounts components both ways.

## 4. Edmonds–Karp maximum flow

**Problem.** Maximum flow in a directed capacity network from a source to a sink.

**Approach.** For every edge keep a residual capacity and a paired reverse residual (reverse edges are essential). Each round: BFS from source to sink on arcs with residual `> 0` (shortest augmenting path in number of arcs), take the bottleneck, augment, emit `AUGMENT` and residual updates. When no path remains, the minimum cut is the set of vertices still reachable from the source in the residual graph; cut edges are the forward edges leaving that set. Antiparallel input edges stay separate arcs. Undirected edges are rejected as bad input for this algorithm.

**Complexity.** `O(V E²)` with BFS augmenting paths (standard Edmonds–Karp bound), adjacency-list residual graph.

**Evidence.** `docs/evidence/B-edmonds-karp.txt`: source `0`, sink `3`, three augmentations, `maxFlow = 5`, cut edges `0,1`, flow equals cut capacity. Residuals after each augment are recorded. `checkFlow` verifies capacity constraints, conservation, and cut equality.

## 5. Testing for family B

Hand-worked cases from the brief: connected MST, equal-weight edges, disconnected forest; path / cycle / no-cut graphs for bridges; multi-path and antiparallel networks for flow. Deliberately wrong results (cycle in an MST, missing bridge, over-capacity flow, wrong cut) are rejected by the validators. Evidence tools call the real algorithms and the real validators; the `.txt` files are generated, not hand-edited.

## 6. GUI notes (this track)

StatePanel draws `LevelView` sections with a `>` highlight and `...` overflow. Result, Menu, Instructions and Map screens follow Theme colours and sizes only. Menu `drawBackground` uses Look v2 `BackgroundScene`. `main` registers Menu, Instructions, Map, Level and Result; finishing a mission stores `lastResult` and opens Result. Algorithms never include GUI headers; `escapecore` builds without SFML.

## 7. Track B missions

| Level | Mission | Algorithm | Play |
|-------|---------|-----------|------|
| 3.1 | Build the Tunnel | Kruskal | Accept / Reject edges in weight order |
| 3.2 | Power the District | Prim from start | Click cheapest crossing edge |
| 5.1 | Find the Weak Point | Bridges + articulation | Two stages: mark bridges, then cut vertices |
| 5.2 | Escape Capacity | Edmonds–Karp | Augment residual paths, then mark min cut |

All four use selection scoring (mistakes, no route heat). `Run` / `Step` play the correct model moves; the Validator checks the player result at `finish`. Level data: `data/levels/act3.json`, `act5.json`.

## 8. Limitations

Not built (and not required by the Phase 2 brief): zoom, pan, drag-to-create edges, force-directed layout, full event-sourcing, undo and replay scrubber. Progress save (B18) and a graph sandbox (B20) are included as optional extras. Hints are implemented in the model and exposed as a Hint button (or H) in the level screen. Menu, map, level and result screens are registered in `main.cpp`. All ten campaign levels have mission classes, level data and factory entries.

## Figures to attach when assembling the PDF

- `docs/evidence/B-kruskal.txt`, `B-prim.txt`, `B-bridges.txt`, `B-edmonds-karp.txt` (four-part evidence)
- `docs/shots/`: `menu.png`, `map.png`, `result-b.png`, `level31-start.png`, `level32-start.png`, `level51-start.png`, `level52-start.png`
