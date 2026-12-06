#include "../harness/TestRunner.h"
#include "../algo/tests.h"

#include "algo/AlgoApi.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <string>

namespace {

struct TestRng {
    unsigned state;

    explicit TestRng(unsigned seed) : state(seed == 0 ? 1u : seed) {
    }

    unsigned next() {
        state = state * 1664525u + 1013904223u;
        return state;
    }

    int range(int lo, int hi) {
        if (hi <= lo) {
            return lo;
        }
        return lo + static_cast<int>(next() % static_cast<unsigned>(hi - lo + 1));
    }
};

void initVertices(Graph& g, int v) {
    g.init();
    for (int i = 0; i < v; ++i) {
        std::string label(1, static_cast<char>('A' + i));
        g.addVertex(label, 60 + i * 80, 120 + (i % 2) * 80);
    }
}

void addChain(Graph& g, int v, int wlo, int whi, bool directed, TestRng& rng) {
    for (int i = 1; i < v; ++i) {
        g.addEdge(i - 1, i, rng.range(wlo, whi), 0, directed, 1);
    }
}

int floodComponents(const Graph& g) {
    bool seen[Limits::MAX_V];
    int stack[Limits::MAX_V];
    for (int i = 0; i < Limits::MAX_V; ++i) {
        seen[i] = false;
    }
    int count = 0;
    for (int s = 0; s < g.vertexCount(); ++s) {
        if (seen[s]) {
            continue;
        }
        ++count;
        int top = 0;
        stack[top++] = s;
        seen[s] = true;
        while (top > 0) {
            const int v = stack[--top];
            for (int k = 0; k < g.adjCount(v); ++k) {
                const int e = g.adjEdge(v, k);
                const int u = g.other(e, v);
                if (u >= 0 && !seen[u]) {
                    seen[u] = true;
                    stack[top++] = u;
                }
            }
        }
    }
    return count;
}

bool independentBipartite(const Graph& g, int color[Limits::MAX_V]) {
    for (int i = 0; i < Limits::MAX_V; ++i) {
        color[i] = -1;
    }
    int queue[Limits::MAX_V];
    for (int s = 0; s < g.vertexCount(); ++s) {
        if (color[s] >= 0) {
            continue;
        }
        int head = 0;
        int tail = 0;
        queue[tail++] = s;
        color[s] = 0;
        while (head < tail) {
            const int v = queue[head++];
            for (int k = 0; k < g.adjCount(v); ++k) {
                const int e = g.adjEdge(v, k);
                const int u = g.other(e, v);
                if (u < 0) {
                    continue;
                }
                if (color[u] < 0) {
                    color[u] = 1 - color[v];
                    queue[tail++] = u;
                } else if (color[u] == color[v]) {
                    return false;
                }
            }
        }
    }
    return true;
}

std::string seedText(unsigned seed) {
    return "seed " + std::to_string(seed);
}

}  // namespace

void runRandomTests(TestRunner& runner) {
    const char* suite = "random";
    for (unsigned seed = 1; seed <= 200; ++seed) {
        TestRng rng(seed);
        const std::string input = seedText(seed);
        Trace quiet;
        quiet.setRecord(false);
        const int v = rng.range(4, 8);

        // BFS layers agree with unit-weight Dijkstra on a connected graph.
        Graph unit;
        initVertices(unit, v);
        addChain(unit, v, 1, 1, false, rng);
        for (int k = 0; k < rng.range(0, 6); ++k) {
            const int a = rng.range(0, v - 1);
            const int b = rng.range(0, v - 1);
            if (a != b) {
                unit.addEdge(a, b, 1, 0, false, 1);
            }
        }
        TraversalResult bfs;
        PathResult unitDijkstra;
        Algo::bfs(unit, 0, bfs, quiet);
        Algo::dijkstra(unit, 0, unitDijkstra, quiet);
        bool layers = bfs.error == ErrorCode::OK &&
                      unitDijkstra.error == ErrorCode::OK &&
                      bfs.orderCount == v;
        for (int i = 0; i < v && layers; ++i) {
            const int dij = unitDijkstra.dist[i];
            layers = bfs.dist[i] == (dij >= Limits::INF ? -1 : dij);
        }
        bool shortestPaths = layers;

        // Dijkstra agrees with Bellman-Ford on non-negative directed weights.
        Graph directed;
        initVertices(directed, v);
        addChain(directed, v, 0, 9, true, rng);
        for (int k = 0; k < rng.range(0, 8); ++k) {
            const int a = rng.range(0, v - 1);
            const int b = rng.range(0, v - 1);
            if (a != b) {
                directed.addEdge(a, b, rng.range(0, 9), 0, true, 1);
            }
        }
        PathResult dij;
        PathResult bf;
        Algo::dijkstra(directed, 0, dij, quiet);
        Algo::bellmanFord(directed, 0, bf, quiet);
        bool sameDist = dij.error == ErrorCode::OK &&
                        bf.error == ErrorCode::OK && !bf.hasNegativeCycle;
        for (int i = 0; i < v && sameDist; ++i) {
            sameDist = dij.dist[i] == bf.dist[i];
        }
        shortestPaths = shortestPaths && sameDist;

        // Kruskal and Prim agree on the same connected weighted graph.
        Graph weighted;
        initVertices(weighted, v);
        addChain(weighted, v, 1, 9, false, rng);
        for (int k = 0; k < rng.range(0, 6); ++k) {
            const int a = rng.range(0, v - 1);
            const int b = rng.range(0, v - 1);
            if (a != b) {
                weighted.addEdge(a, b, rng.range(1, 9), 0, false, 1);
            }
        }
        MstResult kruskal;
        MstResult prim;
        Algo::kruskal(weighted, kruskal, quiet);
        Algo::prim(weighted, 0, prim, quiet);
        const bool mstTotals =
            kruskal.error == ErrorCode::OK && prim.error == ErrorCode::OK &&
            kruskal.connected && prim.connected &&
            kruskal.edgeCount == v - 1 && prim.edgeCount == v - 1 &&
            kruskal.totalWeight == prim.totalWeight;

        // Kahn's order on a DAG is accepted by the independent validator.
        Graph dag;
        initVertices(dag, v);
        for (int i = 0; i < v; ++i) {
            for (int j = i + 1; j < v; ++j) {
                if (rng.range(0, 1) == 0) {
                    dag.addEdge(i, j, 1, 0, true, 1);
                }
            }
        }
        TopoResult topo;
        std::string topoMessage;
        Algo::kahn(dag, topo, quiet);
        const bool kahnDag = topo.error == ErrorCode::OK && !topo.hasCycle &&
                             topo.orderCount == v &&
                             Validator::checkTopo(dag, topo, topoMessage);

        // Bipartite check agrees with an independent BFS two-colouring.
        Graph bip;
        initVertices(bip, v);
        addChain(bip, v, 1, 1, false, rng);
        for (int k = 0; k < rng.range(0, 6); ++k) {
            const int a = rng.range(0, v - 1);
            const int b = rng.range(0, v - 1);
            if (a != b && (a % 2) != (b % 2)) {
                bip.addEdge(a, b, 1, 0, false, 1);
            }
        }
        BipartiteResult bipResult;
        std::string bipMessage;
        int ownColor[Limits::MAX_V];
        const bool ownBipartite = independentBipartite(bip, ownColor);
        Algo::bipartite(bip, bipResult, quiet);
        const bool bipEven = ownBipartite && bipResult.error == ErrorCode::OK &&
                             bipResult.isBipartite &&
                             Validator::checkBipartite(bip, bipResult,
                                                       bipMessage);

        // Adding an edge inside one group creates an odd cycle.
        bip.addEdge(0, 2, 1, 0, false, 1);
        BipartiteResult oddResult;
        std::string oddMessage;
        Algo::bipartite(bip, oddResult, quiet);
        const bool bipOdd = !independentBipartite(bip, ownColor) &&
                            oddResult.error == ErrorCode::OK &&
                            !oddResult.isBipartite &&
                            oddResult.conflictEdge >= 0 &&
                            Validator::checkBipartite(bip, oddResult,
                                                      oddMessage);

        // Component count agrees with an independent flood fill.
        Graph parts;
        initVertices(parts, v);
        addChain(parts, v / 2, 1, 1, false, rng);
        if (v / 2 + 1 < v) {
            parts.addEdge(v / 2, v / 2 + 1, 1, 0, false, 1);
        }
        ComponentsResult components;
        Algo::connectedComponents(parts, components, quiet);
        const bool componentsMatch =
            floodComponents(parts) == components.count;

        const std::string pathsInput = input + " paths";
        const std::string mstInput = input + " mst+topo";
        const std::string bipInput = input + " bipartite+components";
        runner.checkBool(suite, "shortestPaths", pathsInput.c_str(), true,
                         shortestPaths);
        runner.checkBool(suite, "mstTopo", mstInput.c_str(), true,
                         mstTotals && kahnDag);
        runner.checkBool(suite, "bipartiteComponents", bipInput.c_str(), true,
                         bipEven && bipOdd && componentsMatch);
    }
}
