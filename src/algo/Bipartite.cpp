#include "algo/AlgoApi.h"

static bool bipartiteDirected(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static void buildOddCycle(int edgeId, int v, int u, const int* parent,
                          BipartiteResult& out) {
    bool onPath[Limits::MAX_V] = {};
    int x = u;
    while (x >= 0) {
        onPath[x] = true;
        x = parent[x];
    }
    int lca = v;
    while (lca >= 0 && !onPath[lca]) {
        lca = parent[lca];
    }
    int len = 0;
    x = u;
    while (x != lca && x >= 0) {
        out.oddCycle[len++] = x;
        x = parent[x];
    }
    if (lca >= 0) {
        out.oddCycle[len++] = lca;
    }
    int down[Limits::MAX_V];
    int downCount = 0;
    x = v;
    while (x != lca && x >= 0) {
        down[downCount++] = x;
        x = parent[x];
    }
    for (int i = downCount - 1; i >= 0; --i) {
        out.oddCycle[len++] = down[i];
    }
    out.oddCycleLen = len;
    out.conflictEdge = edgeId;
}

int Algo::bipartite(const Graph& g, BipartiteResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.color[i] = -1;
        out.oddCycle[i] = -1;
    }
    out.isBipartite = true;
    out.conflictEdge = -1;
    out.oddCycleLen = 0;
    if (bipartiteDirected(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    int parent[Limits::MAX_V];
    for (int i = 0; i < Limits::MAX_V; ++i) {
        parent[i] = -1;
    }
    int q[Limits::MAX_V];
    bool conflict = false;
    for (int start = 0; start < g.vertexCount() && !conflict; ++start) {
        if (out.color[start] != -1) {
            continue;
        }
        out.color[start] = 0;
        trace.append(StepKind::COLOR, start, 0, 0, 0, "");
        int head = 0;
        int tail = 0;
        q[tail++] = start;
        while (head < tail && !conflict) {
            const int v = q[head++];
            const int count = g.adjCount(v);
            for (int k = 0; k < count; ++k) {
                const int e = g.adjEdge(v, k);
                const int u = g.other(e, v);
                if (out.color[u] == -1) {
                    out.color[u] = 1 - out.color[v];
                    parent[u] = v;
                    q[tail++] = u;
                    trace.append(StepKind::COLOR, u, out.color[u], 0, 0, "");
                } else if (out.color[u] == out.color[v]) {
                    conflict = true;
                    buildOddCycle(e, v, u, parent, out);
                    out.isBipartite = false;
                    trace.append(StepKind::CONFLICT, e, u, v, 0, "");
                    break;
                }
            }
        }
    }
    return out.error;
}
