#include "algo/AlgoApi.h"
#include "util/Sort.h"
#include "util/UnionFind.h"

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

int Algo::kruskal(const Graph& g, MstResult& out, Trace& trace) {
    initMst(out);
    if (hasDirectedEdge(g)) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    const int vertexCount = g.vertexCount();
    const int edgeCount = g.edgeCount();
    int ids[Limits::MAX_E];
    int weights[Limits::MAX_E];
    int scratch[Limits::MAX_E];
    for (int i = 0; i < edgeCount; ++i) {
        ids[i] = i;
        weights[i] = g.edge(i).weight;
    }
    Sort::mergeSortByWeight(ids, weights, scratch, edgeCount);
    UnionFind uf;
    uf.init(vertexCount);
    trace.append(StepKind::INIT, 0, 0, 0, 0, "");
    for (int i = 0; i < edgeCount; ++i) {
        const int id = ids[i];
        const Edge& e = g.edge(id);
        if (uf.unite(e.from, e.to)) {
            out.edges[out.edgeCount] = id;
            ++out.edgeCount;
            out.totalWeight += e.weight;
            trace.append(StepKind::EDGE_ACCEPT, id, e.weight, out.edgeCount,
                         uf.components(), "");
            trace.append(StepKind::UNION, e.from, e.to, uf.components(), 0, "");
        } else {
            trace.append(StepKind::EDGE_REJECT, id, e.weight, uf.find(e.from),
                         uf.find(e.to), "");
        }
    }
    out.components = uf.components();
    out.connected = out.components == 1;
    trace.append(StepKind::DONE, out.edgeCount, out.totalWeight, out.components, 0, "");
    return out.error;
}
