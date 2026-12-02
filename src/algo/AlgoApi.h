#pragma once
#include "graph/Graph.h"
#include "algo/Trace.h"

struct ErrorCode {
    static constexpr int OK = 0;
    static constexpr int ERR_BAD_INPUT = 1;
    static constexpr int ERR_NEGATIVE_WEIGHT = 2;
    static constexpr int ERR_NO_PATH = 3;
};

struct TraversalResult {
    int error;
    int order[Limits::MAX_V];
    int orderCount;
    int parent[Limits::MAX_V];
    int parentEdge[Limits::MAX_V];
    int dist[Limits::MAX_V];
};

struct ComponentsResult {
    int error;
    int comp[Limits::MAX_V];
    int count;
};

struct CycleResult {
    int error;
    bool hasCycle;
    int witnessEdge;
};

struct PathResult {
    int error;
    int dist[Limits::MAX_V];
    int parent[Limits::MAX_V];
    int parentEdge[Limits::MAX_V];
    int settleOrder[Limits::MAX_V];
    int settleCount;
    bool hasNegativeCycle;
    int cycleVertex;
};

struct TopoResult {
    int error;
    int order[Limits::MAX_V];
    int orderCount;
    bool hasCycle;
    int leftover[Limits::MAX_V];
    int leftoverCount;
};

struct BipartiteResult {
    int error;
    int color[Limits::MAX_V];
    bool isBipartite;
    int conflictEdge;
    int oddCycle[Limits::MAX_V];
    int oddCycleLen;
};

struct MstResult {
    int error;
    int edges[Limits::MAX_E];
    int edgeCount;
    int totalWeight;
    bool connected;
    int components;
};

struct BridgeResult {
    int error;
    int bridges[Limits::MAX_E];
    int bridgeCount;
    int articulation[Limits::MAX_V];
    int articulationCount;
    int disc[Limits::MAX_V];
    int low[Limits::MAX_V];
};

struct FlowResult {
    int error;
    int maxFlow;
    int flow[Limits::MAX_E];
    int cutEdges[Limits::MAX_E];
    int cutCount;
    bool reachable[Limits::MAX_V];
};

struct Algo {
    static int bfs(const Graph& g, int source, TraversalResult& out, Trace& trace);
    static int dfs(const Graph& g, int source, TraversalResult& out, Trace& trace);
    static int dfsRecursive(const Graph& g, int source, TraversalResult& out, Trace& trace);
    static int connectedComponents(const Graph& g, ComponentsResult& out, Trace& trace);
    static int hasCycleUndirected(const Graph& g, CycleResult& out, Trace& trace);
    static int dijkstra(const Graph& g, int source, PathResult& out, Trace& trace);
    static int bellmanFord(const Graph& g, int source, PathResult& out, Trace& trace);
    static int kahn(const Graph& g, TopoResult& out, Trace& trace);
    static int bipartite(const Graph& g, BipartiteResult& out, Trace& trace);
    static int kruskal(const Graph& g, MstResult& out, Trace& trace);
    static int prim(const Graph& g, int start, MstResult& out, Trace& trace);
    static int bridges(const Graph& g, BridgeResult& out, Trace& trace);
    static int edmondsKarp(const Graph& g, int source, int sink, FlowResult& out, Trace& trace);
    static int pathTo(const PathResult& r, int target, int* outVertices);
};