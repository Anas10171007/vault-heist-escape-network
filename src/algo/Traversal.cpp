#include "algo/AlgoApi.h"
#include "util/Queue.h"
#include "util/Stack.h"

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
    Queue<int> q;
    out.dist[source] = 0;
    q.enqueue(source);
    trace.append(StepKind::ENQUEUE, source, 0, 0, 0, "");
    while (!q.empty()) {
        const int v = q.dequeue();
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
                q.enqueue(u);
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
    Stack<int> verts;
    Stack<int> nextK;
    out.dist[source] = 0;
    out.order[out.orderCount++] = source;
    trace.append(StepKind::VISIT, source, 0, 0, 0, "");
    trace.append(StepKind::PUSH, source, 0, 0, 0, "");
    verts.push(source);
    nextK.push(0);
    while (!verts.empty()) {
        const int v = verts.top();
        const int k = nextK.top();
        if (k < g.adjCount(v)) {
            nextK.pop();
            nextK.push(k + 1);
            const int e = g.adjEdge(v, k);
            const int u = g.other(e, v);
            if (out.dist[u] == -1) {
                out.dist[u] = out.dist[v] + 1;
                out.parent[u] = v;
                out.parentEdge[u] = e;
                out.order[out.orderCount++] = u;
                trace.append(StepKind::VISIT, u, 0, 0, 0, "");
                trace.append(StepKind::PUSH, u, 0, 0, 0, "");
                verts.push(u);
                nextK.push(0);
            }
        } else {
            trace.append(StepKind::POP, v, 0, 0, 0, "");
            verts.pop();
            nextK.pop();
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
