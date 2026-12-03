#include "algo/AlgoApi.h"

static bool hasDirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

int Algo::connectedComponents(const Graph& g, ComponentsResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    out.count = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.comp[i] = -1;
    }
    if (hasDirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    int q[Limits::MAX_V];
    for (int start = 0; start < g.vertexCount(); ++start) {
        if (out.comp[start] != -1) {
            continue;
        }
        const int id = out.count;
        out.comp[start] = id;
        int head = 0;
        int tail = 0;
        q[tail++] = start;
        trace.append(StepKind::DISCOVER, start, id, 0, 0, "");
        while (head < tail) {
            const int v = q[head++];
            trace.append(StepKind::VISIT, v, id, 0, 0, "");
            const int count = g.adjCount(v);
            for (int k = 0; k < count; ++k) {
                const int e = g.adjEdge(v, k);
                const int u = g.other(e, v);
                if (out.comp[u] == -1) {
                    out.comp[u] = id;
                    q[tail++] = u;
                    trace.append(StepKind::DISCOVER, u, id, 0, 0, "");
                }
            }
        }
        ++out.count;
    }
    return out.error;
}

int Algo::hasCycleUndirected(const Graph& g, CycleResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    out.hasCycle = false;
    out.witnessEdge = -1;
    if (hasDirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    bool seen[Limits::MAX_V] = {};
    int parentEdge[Limits::MAX_V];
    for (int i = 0; i < Limits::MAX_V; ++i) {
        parentEdge[i] = -1;
    }
    int frameV[Limits::MAX_V];
    int frameNext[Limits::MAX_V];
    for (int start = 0; start < g.vertexCount() && !out.hasCycle; ++start) {
        if (seen[start]) {
            continue;
        }
        seen[start] = true;
        trace.append(StepKind::VISIT, start, 0, 0, 0, "");
        int depth = 0;
        frameV[depth] = start;
        frameNext[depth] = 0;
        ++depth;
        while (depth > 0 && !out.hasCycle) {
            const int v = frameV[depth - 1];
            const int k = frameNext[depth - 1];
            if (k < g.adjCount(v)) {
                frameNext[depth - 1] = k + 1;
                const int e = g.adjEdge(v, k);
                if (e == parentEdge[v]) {
                    continue;
                }
                const int u = g.other(e, v);
                if (seen[u]) {
                    out.hasCycle = true;
                    out.witnessEdge = e;
                    trace.append(StepKind::CONFLICT, e, v, u, 0, "");
                } else {
                    seen[u] = true;
                    parentEdge[u] = e;
                    trace.append(StepKind::VISIT, u, 0, 0, 0, "");
                    frameV[depth] = u;
                    frameNext[depth] = 0;
                    ++depth;
                }
            } else {
                --depth;
            }
        }
    }
    return out.error;
}
