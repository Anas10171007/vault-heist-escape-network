#include "validate/Validator.h"
#include "util/UnionFind.h"

static bool anyDirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static long long pathMaxWeight(const Graph& g, const bool* selected, int from,
                               int to) {
    int adjEdge[Limits::MAX_V][Limits::MAX_E];
    int adjCount[Limits::MAX_V] = {};
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (!selected[e]) {
            continue;
        }
        const Edge& edge = g.edge(e);
        adjEdge[edge.from][adjCount[edge.from]++] = e;
        adjEdge[edge.to][adjCount[edge.to]++] = e;
    }
    bool seen[Limits::MAX_V] = {};
    int frameV[Limits::MAX_V];
    int frameNext[Limits::MAX_V];
    long long frameMax[Limits::MAX_V];
    int depth = 0;
    frameV[0] = from;
    frameNext[0] = 0;
    frameMax[0] = -1000000000000000000LL;
    seen[from] = true;
    while (depth >= 0) {
        const int v = frameV[depth];
        if (v == to) {
            return frameMax[depth];
        }
        if (frameNext[depth] < adjCount[v]) {
            const int id = adjEdge[v][frameNext[depth]];
            ++frameNext[depth];
            const int u = g.other(id, v);
            if (seen[u]) {
                continue;
            }
            seen[u] = true;
            long long best = frameMax[depth];
            if (g.edge(id).weight > best) {
                best = g.edge(id).weight;
            }
            ++depth;
            frameV[depth] = u;
            frameNext[depth] = 0;
            frameMax[depth] = best;
        } else {
            --depth;
        }
    }
    return -1000000000000000000LL;
}

bool Validator::checkMst(const Graph& g, const MstResult& r, std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyDirectedEdge(g)) {
        message = "directed edge";
        return false;
    }
    if (r.edgeCount < 0 || r.edgeCount > Limits::MAX_E) {
        message = "edge count";
        return false;
    }
    UnionFind all;
    all.init(g.vertexCount());
    for (int e = 0; e < g.edgeCount(); ++e) {
        all.unite(g.edge(e).from, g.edge(e).to);
    }
    const int refComponents = all.components();
    if (r.components != refComponents) {
        message = "components";
        return false;
    }
    if (r.connected != (refComponents == 1)) {
        message = "connected flag";
        return false;
    }
    bool selected[Limits::MAX_E] = {};
    UnionFind tree;
    tree.init(g.vertexCount());
    long long weightSum = 0;
    for (int i = 0; i < r.edgeCount; ++i) {
        const int id = r.edges[i];
        if (id < 0 || id >= g.edgeCount()) {
            message = "bad edge id";
            return false;
        }
        if (selected[id]) {
            message = "duplicate edge";
            return false;
        }
        selected[id] = true;
        const Edge& e = g.edge(id);
        if (!tree.unite(e.from, e.to)) {
            message = "cycle";
            return false;
        }
        weightSum += e.weight;
    }
    if (tree.components() != refComponents) {
        message = "not spanning";
        return false;
    }
    if (static_cast<long long>(r.totalWeight) != weightSum) {
        message = "total weight";
        return false;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (selected[e]) {
            continue;
        }
        const Edge& edge = g.edge(e);
        if (!tree.connected(edge.from, edge.to)) {
            continue;
        }
        const long long pathMax = pathMaxWeight(g, selected, edge.from, edge.to);
        if (pathMax > edge.weight) {
            message = "not minimum";
            return false;
        }
    }
    message = "ok";
    return true;
}
