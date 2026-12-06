#include "algo/AlgoApi.h"
#include "util/MinHeap.h"

static void initMst(MstResult& out) {
    out.error = ErrorCode::OK;
    out.edgeCount = 0;
    out.totalWeight = 0;
    out.connected = false;
    out.components = 0;
    for (int i = 0; i < Limits::MAX_E; ++i) {
        out.edges[i] = -1;
    }
}

static bool hasDirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

int Algo::prim(const Graph& g, int start, MstResult& out, Trace& trace) {
    initMst(out);
    if (hasDirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    if (start < 0 || start >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    const int vertexCount = g.vertexCount();
    bool inTree[Limits::MAX_V] = {};
    MinHeap heap;
    trace.append(StepKind::INIT, 0, start, 0, 0, "");
    int components = 0;
    int root = start;
    while (true) {
        inTree[root] = true;
        ++components;
        trace.append(StepKind::DISCOVER, root, components, 0, 0, "");
        const int rootAdj = g.adjCount(root);
        for (int k = 0; k < rootAdj; ++k) {
            const int id = g.adjEdge(root, k);
            const int target = g.other(id, root);
            if (!inTree[target]) {
                heap.push(g.edge(id).weight, id);
            }
        }
        while (!heap.empty()) {
            int weight = 0;
            int id = -1;
            heap.pop(weight, id);
            const Edge& e = g.edge(id);
            int target = -1;
            if (inTree[e.from] && !inTree[e.to]) {
                target = e.to;
            } else if (inTree[e.to] && !inTree[e.from]) {
                target = e.from;
            } else {
                trace.append(StepKind::EDGE_REJECT, id, weight, target, 0, "");
                continue;
            }
            inTree[target] = true;
            out.edges[out.edgeCount] = id;
            ++out.edgeCount;
            out.totalWeight += weight;
            trace.append(StepKind::EDGE_ACCEPT, id, weight, out.edgeCount,
                         components, "");
            trace.append(StepKind::DISCOVER, target, components, 0, 0, "");
            const int adjCount = g.adjCount(target);
            for (int k = 0; k < adjCount; ++k) {
                const int nextId = g.adjEdge(target, k);
                const int nextTarget = g.other(nextId, target);
                if (!inTree[nextTarget]) {
                    heap.push(g.edge(nextId).weight, nextId);
                }
            }
        }
        int next = -1;
        for (int v = 0; v < vertexCount; ++v) {
            if (!inTree[v]) {
                next = v;
                break;
            }
        }
        if (next < 0) {
            break;
        }
        root = next;
    }
    out.components = components;
    out.connected = out.components == 1;
    trace.append(StepKind::DONE, out.edgeCount, out.totalWeight, out.components, 0, "");
    return out.error;
}
