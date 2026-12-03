#include "algo/AlgoApi.h"

static void initTraversal(TraversalResult& out) {
    out.error = ErrorCode::OK;
    out.orderCount = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.order[i] = -1;
        out.parent[i] = -1;
        out.parentEdge[i] = -1;
        out.dist[i] = -1;
    }
}

static void dfsRecVisit(const Graph& g, int v, TraversalResult& out, Trace& trace) {
    out.order[out.orderCount++] = v;
    trace.append(StepKind::VISIT, v, 0, 0, 0, "");
    trace.append(StepKind::PUSH, v, 0, 0, 0, "");
    const int count = g.adjCount(v);
    for (int k = 0; k < count; ++k) {
        const int e = g.adjEdge(v, k);
        const int u = g.other(e, v);
        if (out.dist[u] == -1) {
            out.dist[u] = out.dist[v] + 1;
            out.parent[u] = v;
            out.parentEdge[u] = e;
            dfsRecVisit(g, u, out, trace);
        }
    }
    trace.append(StepKind::POP, v, 0, 0, 0, "");
}

int Algo::bfs(const Graph& g, int source, TraversalResult& out, Trace& trace) {
    initTraversal(out);
    if (source < 0 || source >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    out.dist[source] = 0;
    q[tail++] = source;
    trace.append(StepKind::ENQUEUE, source, 0, 0, 0, "");
    while (head < tail) {
        const int v = q[head++];
        trace.append(StepKind::DEQUEUE, v, 0, 0, 0, "");
        out.order[out.orderCount++] = v;
        trace.append(StepKind::VISIT, v, 0, 0, 0, "");
        const int count = g.adjCount(v);
        for (int k = 0; k < count; ++k) {
            const int e = g.adjEdge(v, k);
            const int u = g.other(e, v);
            if (out.dist[u] == -1) {
                out.dist[u] = out.dist[v] + 1;
                out.parent[u] = v;
                out.parentEdge[u] = e;
                q[tail++] = u;
                trace.append(StepKind::ENQUEUE, u, 0, 0, 0, "");
            }
        }
    }
    return out.error;
}

int Algo::dfs(const Graph& g, int source, TraversalResult& out, Trace& trace) {
    initTraversal(out);
    if (source < 0 || source >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    int frameV[Limits::MAX_V];
    int frameNext[Limits::MAX_V];
    int depth = 0;
    out.dist[source] = 0;
    out.order[out.orderCount++] = source;
    trace.append(StepKind::VISIT, source, 0, 0, 0, "");
    trace.append(StepKind::PUSH, source, 0, 0, 0, "");
    frameV[depth] = source;
    frameNext[depth] = 0;
    ++depth;
    while (depth > 0) {
        const int v = frameV[depth - 1];
        const int k = frameNext[depth - 1];
        if (k < g.adjCount(v)) {
            frameNext[depth - 1] = k + 1;
            const int e = g.adjEdge(v, k);
            const int u = g.other(e, v);
            if (out.dist[u] == -1) {
                out.dist[u] = out.dist[v] + 1;
                out.parent[u] = v;
                out.parentEdge[u] = e;
                out.order[out.orderCount++] = u;
                trace.append(StepKind::VISIT, u, 0, 0, 0, "");
                trace.append(StepKind::PUSH, u, 0, 0, 0, "");
                frameV[depth] = u;
                frameNext[depth] = 0;
                ++depth;
            }
        } else {
            trace.append(StepKind::POP, v, 0, 0, 0, "");
            --depth;
        }
    }
    return out.error;
}

int Algo::dfsRecursive(const Graph& g, int source, TraversalResult& out, Trace& trace) {
    initTraversal(out);
    if (source < 0 || source >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    out.dist[source] = 0;
    dfsRecVisit(g, source, out, trace);
    return out.error;
}
