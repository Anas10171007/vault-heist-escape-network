#include "algo/AlgoApi.h"

static bool hasDirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static void bridgeVisit(const Graph& g, int v, int parentVertex, int parentEdge,
                        int& time, BridgeResult& out, Trace& trace,
                        bool* isBridge, bool* isArt, int* children) {
    out.disc[v] = time;
    out.low[v] = time;
    ++time;
    trace.append(StepKind::DISCOVER, v, parentVertex, out.disc[v], 0, "");
    trace.append(StepKind::LOW_UPDATE, v, out.low[v], out.disc[v], 0, "");
    int childCount = 0;
    const int adjCount = g.adjCount(v);
    for (int k = 0; k < adjCount; ++k) {
        const int id = g.adjEdge(v, k);
        if (id == parentEdge) {
            continue;
        }
        const int u = g.other(id, v);
        if (out.disc[u] == -1) {
            ++childCount;
            bridgeVisit(g, u, v, id, time, out, trace, isBridge, isArt, children);
            if (out.low[u] < out.low[v]) {
                out.low[v] = out.low[u];
                trace.append(StepKind::LOW_UPDATE, v, out.low[v], u, 0, "");
            }
            if (out.low[u] > out.disc[v]) {
                isBridge[id] = true;
            }
            if (out.low[u] >= out.disc[v]) {
                isArt[v] = true;
            }
        } else if (out.disc[u] < out.low[v]) {
            out.low[v] = out.disc[u];
            trace.append(StepKind::LOW_UPDATE, v, out.low[v], u, 0, "");
        }
    }
    children[v] = childCount;
}

int Algo::bridges(const Graph& g, BridgeResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    out.bridgeCount = 0;
    out.articulationCount = 0;
    for (int i = 0; i < Limits::MAX_E; ++i) {
        out.bridges[i] = -1;
    }
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.articulation[i] = -1;
        out.disc[i] = -1;
        out.low[i] = -1;
    }
    if (hasDirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    bool isBridge[Limits::MAX_E] = {};
    bool isArt[Limits::MAX_V] = {};
    int children[Limits::MAX_V] = {};
    trace.append(StepKind::INIT, 0, 0, 0, 0, "");
    int time = 0;
    for (int start = 0; start < g.vertexCount(); ++start) {
        if (out.disc[start] != -1) {
            continue;
        }
        bridgeVisit(g, start, -1, -1, time, out, trace, isBridge, isArt, children);
        if (children[start] > 1) {
            isArt[start] = true;
        } else {
            isArt[start] = false;
        }
    }
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (isBridge[i]) {
            out.bridges[out.bridgeCount] = i;
            ++out.bridgeCount;
            trace.append(StepKind::EDGE_ACCEPT, i, g.edge(i).weight, 0, 0, "");
        }
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (isArt[v]) {
            out.articulation[out.articulationCount] = v;
            ++out.articulationCount;
        }
    }
    trace.append(StepKind::DONE, out.bridgeCount, out.articulationCount, 0, 0, "");
    return out.error;
}
