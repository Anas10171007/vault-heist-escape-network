#include "algo/AlgoApi.h"

static bool relaxPathEdge(int edgeId, int from, int to, int weight,
                          PathResult& out, Trace& trace, int pass) {
    if (out.dist[from] == Limits::INF) {
        return false;
    }
    const long long candidate = static_cast<long long>(out.dist[from]) + weight;
    if (candidate < out.dist[to]) {
        out.dist[to] = static_cast<int>(candidate);
        out.parent[to] = from;
        out.parentEdge[to] = edgeId;
        trace.append(StepKind::RELAX, edgeId, to, out.dist[to], pass, "");
        return true;
    }
    return false;
}

static bool relaxPath(int edgeId, const Edge& e, PathResult& out, Trace& trace, int pass) {
    bool changed = false;
    if (e.directed) {
        if (relaxPathEdge(edgeId, e.from, e.to, e.weight, out, trace, pass)) {
            changed = true;
        }
    } else {
        if (relaxPathEdge(edgeId, e.from, e.to, e.weight, out, trace, pass)) {
            changed = true;
        }
        if (relaxPathEdge(edgeId, e.to, e.from, e.weight, out, trace, pass)) {
            changed = true;
        }
    }
    return changed;
}

int Algo::bellmanFord(const Graph& g, int source, PathResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.dist[i] = Limits::INF;
        out.parent[i] = -1;
        out.parentEdge[i] = -1;
        out.settleOrder[i] = -1;
    }
    out.settleCount = 0;
    out.hasNegativeCycle = false;
    out.cycleVertex = -1;
    if (source < 0 || source >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    out.dist[source] = 0;
    trace.append(StepKind::INIT, 0, source, 0, 0, "");
    const int vCount = g.vertexCount();
    for (int pass = 1; pass < vCount; ++pass) {
        trace.append(StepKind::INIT, pass, 0, 0, 0, "");
        bool changed = false;
        for (int i = 0; i < g.edgeCount(); ++i) {
            if (relaxPath(i, g.edge(i), out, trace, pass)) {
                changed = true;
            }
        }
        if (!changed) {
            break;
        }
    }
    int cycleTarget = -1;
    bool negative = false;
    for (int i = 0; i < g.edgeCount(); ++i) {
        const Edge& e = g.edge(i);
        if (e.directed) {
            if (relaxPathEdge(i, e.from, e.to, e.weight, out, trace, vCount)) {
                negative = true;
                if (cycleTarget == -1) {
                    cycleTarget = e.to;
                }
            }
        } else {
            if (relaxPathEdge(i, e.from, e.to, e.weight, out, trace, vCount)) {
                negative = true;
                if (cycleTarget == -1) {
                    cycleTarget = e.to;
                }
            }
            if (relaxPathEdge(i, e.to, e.from, e.weight, out, trace, vCount)) {
                negative = true;
                if (cycleTarget == -1) {
                    cycleTarget = e.from;
                }
            }
        }
    }
    if (negative) {
        out.hasNegativeCycle = true;
        int v = cycleTarget;
        for (int i = 0; i < vCount; ++i) {
            if (out.parent[v] < 0) {
                break;
            }
            v = out.parent[v];
        }
        out.cycleVertex = v;
    }
    return out.error;
}

int Algo::pathTo(const PathResult& r, int target, int* outVertices) {
    if (target < 0 || target >= Limits::MAX_V || outVertices == nullptr) {
        return -1;
    }
    if (r.error != ErrorCode::OK) {
        return -1;
    }
    if (r.hasNegativeCycle) {
        return 0;
    }
    if (r.dist[target] == Limits::INF) {
        return 0;
    }
    int reverse[Limits::MAX_V];
    int count = 0;
    int v = target;
    while (v >= 0) {
        if (count >= Limits::MAX_V || v >= Limits::MAX_V) {
            return 0;
        }
        reverse[count++] = v;
        v = r.parent[v];
    }
    for (int i = 0; i < count; ++i) {
        outVertices[i] = reverse[count - 1 - i];
    }
    return count;
}
