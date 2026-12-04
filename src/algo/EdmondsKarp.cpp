#include "algo/AlgoApi.h"

static bool hasUndirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (!g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static int arcEdge(int arc) {
    return arc >> 1;
}

static bool arcForward(int arc) {
    return (arc & 1) == 0;
}

static int arcFrom(const Graph& g, int arc) {
    const int e = arcEdge(arc);
    if (arcForward(arc)) {
        return g.edge(e).from;
    }
    return g.edge(e).to;
}

static int arcTo(const Graph& g, int arc) {
    const int e = arcEdge(arc);
    if (arcForward(arc)) {
        return g.edge(e).to;
    }
    return g.edge(e).from;
}

static int arcResidual(const Graph& g, const int* flow, int arc) {
    const int e = arcEdge(arc);
    if (arcForward(arc)) {
        return g.edge(e).capacity - flow[e];
    }
    return flow[e];
}

static void buildArcs(const Graph& g,
                      int arcs[Limits::MAX_V][Limits::MAX_E * 2],
                      int* arcCounts) {
    for (int v = 0; v < Limits::MAX_V; ++v) {
        arcCounts[v] = 0;
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        int count = 0;
        for (int e = 0; e < g.edgeCount(); ++e) {
            if (g.edge(e).from == v) {
                arcs[v][count++] = 2 * e;
            }
        }
        for (int e = 0; e < g.edgeCount(); ++e) {
            if (g.edge(e).to == v) {
                arcs[v][count++] = 2 * e + 1;
            }
        }
        arcCounts[v] = count;
    }
}

static bool findResidualPath(const Graph& g, const int* flow, int source, int sink,
                             const int arcs[Limits::MAX_V][Limits::MAX_E * 2],
                             const int* arcCounts, int* parentArc, int* pathLength) {
    bool visited[Limits::MAX_V] = {};
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    for (int v = 0; v < Limits::MAX_V; ++v) {
        parentArc[v] = -1;
    }
    visited[source] = true;
    q[tail++] = source;
    bool found = false;
    while (head < tail && !found) {
        const int v = q[head++];
        const int count = arcCounts[v];
        for (int k = 0; k < count; ++k) {
            const int arc = arcs[v][k];
            if (arcResidual(g, flow, arc) <= 0) {
                continue;
            }
            const int u = arcTo(g, arc);
            if (visited[u]) {
                continue;
            }
            visited[u] = true;
            parentArc[u] = arc;
            if (u == sink) {
                found = true;
                break;
            }
            q[tail++] = u;
        }
    }
    if (!found) {
        return false;
    }
    int length = 0;
    int v = sink;
    while (v != source) {
        ++length;
        v = arcFrom(g, parentArc[v]);
    }
    *pathLength = length;
    return true;
}

static void residualReach(const Graph& g, const int* flow, int source,
                          const int arcs[Limits::MAX_V][Limits::MAX_E * 2],
                          const int* arcCounts, bool* reachable) {
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    reachable[source] = true;
    q[tail++] = source;
    while (head < tail) {
        const int v = q[head++];
        const int count = arcCounts[v];
        for (int k = 0; k < count; ++k) {
            const int arc = arcs[v][k];
            if (arcResidual(g, flow, arc) <= 0) {
                continue;
            }
            const int u = arcTo(g, arc);
            if (!reachable[u]) {
                reachable[u] = true;
                q[tail++] = u;
            }
        }
    }
}

int Algo::edmondsKarp(const Graph& g, int source, int sink, FlowResult& out,
                      Trace& trace) {
    out.error = ErrorCode::OK;
    out.maxFlow = 0;
    out.cutCount = 0;
    for (int e = 0; e < Limits::MAX_E; ++e) {
        out.flow[e] = 0;
        out.cutEdges[e] = -1;
    }
    for (int v = 0; v < Limits::MAX_V; ++v) {
        out.reachable[v] = false;
    }
    if (hasUndirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    if (source < 0 || source >= g.vertexCount() || sink < 0 ||
        sink >= g.vertexCount() || source == sink) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (g.edge(e).capacity < 0) {
            out.error = ErrorCode::ERR_BAD_INPUT;
            return out.error;
        }
    }
    int arcs[Limits::MAX_V][Limits::MAX_E * 2];
    int arcCounts[Limits::MAX_V];
    buildArcs(g, arcs, arcCounts);
    trace.append(StepKind::INIT, 0, source, sink, 0, "");
    int parentArc[Limits::MAX_V];
    int pathLength = 0;
    while (findResidualPath(g, out.flow, source, sink, arcs, arcCounts, parentArc,
                            &pathLength)) {
        int pathArcs[Limits::MAX_V];
        int pathCount = 0;
        int v = sink;
        while (v != source) {
            pathArcs[pathCount] = parentArc[v];
            ++pathCount;
            v = arcFrom(g, parentArc[v]);
        }
        int delta = -1;
        for (int i = 0; i < pathCount; ++i) {
            const int r = arcResidual(g, out.flow, pathArcs[i]);
            if (delta < 0 || r < delta) {
                delta = r;
            }
        }
        for (int i = pathCount - 1; i >= 0; --i) {
            const int arc = pathArcs[i];
            const int e = arcEdge(arc);
            if (arcForward(arc)) {
                out.flow[e] += delta;
            } else {
                out.flow[e] -= delta;
            }
            trace.append(StepKind::FLOW_UPDATE, e, out.flow[e], delta, 0, "");
        }
        out.maxFlow += delta;
        trace.append(StepKind::AUGMENT, pathLength, delta, out.maxFlow, sink, "");
    }
    residualReach(g, out.flow, source, arcs, arcCounts, out.reachable);
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (out.reachable[g.edge(e).from] && !out.reachable[g.edge(e).to]) {
            out.cutEdges[out.cutCount] = e;
            ++out.cutCount;
            trace.append(StepKind::CUT, e, g.edge(e).capacity, 0, 0, "");
        }
    }
    trace.append(StepKind::DONE, out.maxFlow, out.cutCount, 0, 0, "");
    return out.error;
}
