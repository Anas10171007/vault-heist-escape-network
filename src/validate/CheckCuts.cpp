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

static int componentCount(const Graph& g, int skipVertex, int skipEdge) {
    UnionFind uf;
    uf.init(g.vertexCount());
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (e == skipEdge) {
            continue;
        }
        const Edge& edge = g.edge(e);
        if (edge.from == skipVertex || edge.to == skipVertex) {
            continue;
        }
        uf.unite(edge.from, edge.to);
    }
    int count = 0;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (v != skipVertex && uf.find(v) == v) {
            ++count;
        }
    }
    return count;
}

bool Validator::checkBridges(const Graph& g, const BridgeResult& r,
                             std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyDirectedEdge(g)) {
        message = "directed edge";
        return false;
    }
    const int refComponents = componentCount(g, -1, -1);
    bool expectedBridge[Limits::MAX_E] = {};
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (componentCount(g, -1, e) > refComponents) {
            expectedBridge[e] = true;
        }
    }
    bool expectedArt[Limits::MAX_V] = {};
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (componentCount(g, v, -1) > refComponents) {
            expectedArt[v] = true;
        }
    }
    if (r.bridgeCount < 0 || r.bridgeCount > Limits::MAX_E) {
        message = "bridge count";
        return false;
    }
    bool gotBridge[Limits::MAX_E] = {};
    for (int i = 0; i < r.bridgeCount; ++i) {
        const int id = r.bridges[i];
        if (id < 0 || id >= g.edgeCount()) {
            message = "bad bridge id";
            return false;
        }
        if (gotBridge[id]) {
            message = "duplicate bridge";
            return false;
        }
        if (!expectedBridge[id]) {
            message = "not a bridge";
            return false;
        }
        gotBridge[id] = true;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (expectedBridge[e] && !gotBridge[e]) {
            message = "missing bridge";
            return false;
        }
    }
    if (r.articulationCount < 0 || r.articulationCount > Limits::MAX_V) {
        message = "articulation count";
        return false;
    }
    bool gotArt[Limits::MAX_V] = {};
    for (int i = 0; i < r.articulationCount; ++i) {
        const int v = r.articulation[i];
        if (v < 0 || v >= g.vertexCount()) {
            message = "bad articulation";
            return false;
        }
        if (gotArt[v]) {
            message = "duplicate articulation";
            return false;
        }
        if (!expectedArt[v]) {
            message = "not articulation";
            return false;
        }
        gotArt[v] = true;
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (expectedArt[v] && !gotArt[v]) {
            message = "missing articulation";
            return false;
        }
    }
    if (g.vertexCount() > 0 && r.disc[0] != 0) {
        message = "disc start";
        return false;
    }
    bool usedDisc[Limits::MAX_V] = {};
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (r.disc[v] < -1 || r.disc[v] >= g.vertexCount()) {
            message = "bad disc";
            return false;
        }
        if (r.disc[v] == -1) {
            if (r.low[v] != -1) {
                message = "bad low";
                return false;
            }
            continue;
        }
        if (usedDisc[r.disc[v]]) {
            message = "duplicate disc";
            return false;
        }
        usedDisc[r.disc[v]] = true;
        if (r.low[v] < 0 || r.low[v] > r.disc[v]) {
            message = "bad low";
            return false;
        }
    }
    message = "ok";
    return true;
}
