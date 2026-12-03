#include "algo/AlgoApi.h"

int Algo::kahn(const Graph& g, TopoResult& out, Trace& trace) {
    out.error = ErrorCode::OK;
    out.orderCount = 0;
    out.hasCycle = false;
    out.leftoverCount = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.order[i] = -1;
        out.leftover[i] = -1;
    }
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (!g.edge(i).directed) {
            out.error = ErrorCode::ERR_BAD_INPUT;
            return out.error;
        }
    }
    int inDeg[Limits::MAX_V] = {};
    for (int i = 0; i < g.edgeCount(); ++i) {
        ++inDeg[g.edge(i).to];
    }
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (inDeg[v] == 0) {
            q[tail++] = v;
            trace.append(StepKind::ENQUEUE, v, 0, 0, 0, "");
        }
    }
    bool placed[Limits::MAX_V] = {};
    while (head < tail) {
        const int v = q[head++];
        trace.append(StepKind::DEQUEUE, v, 0, 0, 0, "");
        out.order[out.orderCount++] = v;
        placed[v] = true;
        const int count = g.adjCount(v);
        for (int k = 0; k < count; ++k) {
            const int e = g.adjEdge(v, k);
            const int u = g.other(e, v);
            --inDeg[u];
            trace.append(StepKind::RELAX, e, u, inDeg[u], 0, "");
            if (inDeg[u] == 0) {
                q[tail++] = u;
                trace.append(StepKind::ENQUEUE, u, 0, 0, 0, "");
            }
        }
    }
    if (out.orderCount < g.vertexCount()) {
        out.hasCycle = true;
        for (int v = 0; v < g.vertexCount(); ++v) {
            if (!placed[v]) {
                out.leftover[out.leftoverCount++] = v;
            }
        }
    }
    return out.error;
}
