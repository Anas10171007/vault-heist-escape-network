#include "validate/Validator.h"

static bool anyDirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static bool anyUndirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (!g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static int countComponents(const Graph& g, int* comp) {
    for (int i = 0; i < Limits::MAX_V; ++i) {
        comp[i] = -1;
    }
    int count = 0;
    int q[Limits::MAX_V];
    for (int start = 0; start < g.vertexCount(); ++start) {
        if (comp[start] != -1) {
            continue;
        }
        comp[start] = count;
        int head = 0;
        int tail = 0;
        q[tail++] = start;
        while (head < tail) {
            const int v = q[head++];
            const int n = g.adjCount(v);
            for (int k = 0; k < n; ++k) {
                const int e = g.adjEdge(v, k);
                const int u = g.other(e, v);
                if (comp[u] == -1) {
                    comp[u] = count;
                    q[tail++] = u;
                }
            }
        }
        ++count;
    }
    return count;
}

static bool edgeConnects(const Graph& g, int edgeId, int from, int to) {
    if (edgeId < 0 || edgeId >= g.edgeCount()) {
        return false;
    }
    const Edge& e = g.edge(edgeId);
    if (e.directed) {
        return e.from == from && e.to == to;
    }
    return (e.from == from && e.to == to) || (e.from == to && e.to == from);
}

static bool relaxLong(long long* dist, int from, int to, int weight, long long none) {
    if (dist[from] == none) {
        return false;
    }
    const long long candidate = dist[from] + weight;
    if (candidate < dist[to]) {
        dist[to] = candidate;
        return true;
    }
    return false;
}

static bool reachableNegativeCycle(const Graph& g, int source, int* cycleVertex) {
    const long long none = 1000000000000000000LL;
    long long dist[Limits::MAX_V];
    for (int i = 0; i < Limits::MAX_V; ++i) {
        dist[i] = none;
    }
    dist[source] = 0;
    const int vCount = g.vertexCount();
    for (int pass = 1; pass < vCount; ++pass) {
        for (int i = 0; i < g.edgeCount(); ++i) {
            const Edge& e = g.edge(i);
            relaxLong(dist, e.from, e.to, e.weight, none);
            if (!e.directed) {
                relaxLong(dist, e.to, e.from, e.weight, none);
            }
        }
    }
    for (int i = 0; i < g.edgeCount(); ++i) {
        const Edge& e = g.edge(i);
        if (dist[e.from] != none && dist[e.from] + e.weight < dist[e.to]) {
            *cycleVertex = e.to;
            return true;
        }
        if (!e.directed && dist[e.to] != none && dist[e.to] + e.weight < dist[e.from]) {
            *cycleVertex = e.from;
            return true;
        }
    }
    return false;
}

bool Validator::checkTraversal(const Graph& g, int source,
                               const TraversalResult& r, std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (source < 0 || source >= g.vertexCount()) {
        message = "bad source";
        return false;
    }
    bool reach[Limits::MAX_V] = {};
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    reach[source] = true;
    q[tail++] = source;
    while (head < tail) {
        const int v = q[head++];
        const int n = g.adjCount(v);
        for (int k = 0; k < n; ++k) {
            const int e = g.adjEdge(v, k);
            const int u = g.other(e, v);
            if (!reach[u]) {
                reach[u] = true;
                q[tail++] = u;
            }
        }
    }
    int reachCount = 0;
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (reach[v]) {
            ++reachCount;
        }
    }
    if (r.orderCount != reachCount) {
        message = "order count";
        return false;
    }
    if (r.orderCount <= 0 || r.order[0] != source) {
        message = "order first";
        return false;
    }
    bool seen[Limits::MAX_V] = {};
    for (int i = 0; i < r.orderCount; ++i) {
        const int v = r.order[i];
        if (v < 0 || v >= g.vertexCount()) {
            message = "order value";
            return false;
        }
        if (seen[v]) {
            message = "order repeat";
            return false;
        }
        seen[v] = true;
        if (!reach[v]) {
            message = "order unreachable";
            return false;
        }
    }
    if (r.parent[source] != -1) {
        message = "source parent";
        return false;
    }
    if (r.dist[source] != 0) {
        message = "source dist";
        return false;
    }
    for (int i = 0; i < r.orderCount; ++i) {
        const int v = r.order[i];
        if (v == source) {
            continue;
        }
        const int p = r.parent[v];
        const int pe = r.parentEdge[v];
        if (p < 0 || p >= g.vertexCount() || !seen[p]) {
            message = "bad parent";
            return false;
        }
        if (!edgeConnects(g, pe, p, v)) {
            message = "bad parent edge";
            return false;
        }
        if (r.dist[p] < 0 || r.dist[v] != r.dist[p] + 1) {
            message = "bad dist";
            return false;
        }
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (reach[v]) {
            if (r.dist[v] < 0) {
                message = "bad dist";
                return false;
            }
        } else if (r.dist[v] != -1) {
            message = "unreached dist";
            return false;
        }
    }
    message = "ok";
    return true;
}

bool Validator::checkComponents(const Graph& g, const ComponentsResult& r,
                                std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyDirectedEdge(g)) {
        message = "directed edge";
        return false;
    }
    int ref[Limits::MAX_V];
    const int refCount = countComponents(g, ref);
    if (r.count != refCount) {
        message = "count mismatch";
        return false;
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (r.comp[v] < 0 || r.comp[v] >= r.count) {
            message = "bad comp id";
            return false;
        }
    }
    for (int a = 0; a < g.vertexCount(); ++a) {
        for (int b = 0; b < g.vertexCount(); ++b) {
            const bool same = r.comp[a] == r.comp[b];
            const bool sameRef = ref[a] == ref[b];
            if (same != sameRef) {
                message = "comp relation";
                return false;
            }
        }
    }
    if (g.edgeCount() - g.vertexCount() + refCount < 0) {
        message = "edge count";
        return false;
    }
    message = "ok";
    return true;
}

bool Validator::checkCycle(const Graph& g, const CycleResult& r, std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyDirectedEdge(g)) {
        message = "directed edge";
        return false;
    }
    int ref[Limits::MAX_V];
    const int refCount = countComponents(g, ref);
    const bool expected = g.edgeCount() > g.vertexCount() - refCount;
    if (r.hasCycle != expected) {
        message = "cycle flag";
        return false;
    }
    if (r.hasCycle) {
        if (r.witnessEdge < 0 || r.witnessEdge >= g.edgeCount()) {
            message = "witness edge";
            return false;
        }
    } else if (r.witnessEdge != -1) {
        message = "witness edge";
        return false;
    }
    message = "ok";
    return true;
}

bool Validator::checkShortestPath(const Graph& g, int source,
                                  const PathResult& r, std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (source < 0 || source >= g.vertexCount()) {
        message = "bad source";
        return false;
    }
    if (r.dist[source] != 0) {
        message = "source dist";
        return false;
    }
    if (r.hasNegativeCycle) {
        int found = -1;
        if (!reachableNegativeCycle(g, source, &found)) {
            message = "no negative cycle";
            return false;
        }
        if (r.cycleVertex < 0 || r.cycleVertex >= g.vertexCount()) {
            message = "bad cycle vertex";
            return false;
        }
        message = "ok";
        return true;
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (v == source || r.dist[v] == Limits::INF) {
            continue;
        }
        const int p = r.parent[v];
        const int pe = r.parentEdge[v];
        if (p < 0 || p >= g.vertexCount()) {
            message = "bad parent";
            return false;
        }
        if (!edgeConnects(g, pe, p, v)) {
            message = "bad parent edge";
            return false;
        }
        const long long expected = static_cast<long long>(r.dist[p]) + g.edge(pe).weight;
        if (expected != r.dist[v]) {
            message = "bad dist";
            return false;
        }
    }
    for (int i = 0; i < g.edgeCount(); ++i) {
        const Edge& e = g.edge(i);
        if (r.dist[e.from] != Limits::INF) {
            const long long candidate = static_cast<long long>(r.dist[e.from]) + e.weight;
            if (static_cast<long long>(r.dist[e.to]) > candidate) {
                message = "edge inequality";
                return false;
            }
        }
        if (!e.directed && r.dist[e.to] != Limits::INF) {
            const long long candidate = static_cast<long long>(r.dist[e.to]) + e.weight;
            if (static_cast<long long>(r.dist[e.from]) > candidate) {
                message = "edge inequality";
                return false;
            }
        }
    }
    message = "ok";
    return true;
}

bool Validator::checkTopo(const Graph& g, const TopoResult& r, std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyUndirectedEdge(g)) {
        message = "undirected edge";
        return false;
    }
    if (r.orderCount < 0 || r.orderCount > g.vertexCount()) {
        message = "order count";
        return false;
    }
    bool inOrder[Limits::MAX_V] = {};
    int pos[Limits::MAX_V];
    for (int i = 0; i < Limits::MAX_V; ++i) {
        pos[i] = -1;
    }
    for (int i = 0; i < r.orderCount; ++i) {
        const int v = r.order[i];
        if (v < 0 || v >= g.vertexCount() || pos[v] != -1) {
            message = "order repeat";
            return false;
        }
        pos[v] = i;
        inOrder[v] = true;
    }
    if (!r.hasCycle) {
        if (r.orderCount != g.vertexCount()) {
            message = "order count";
            return false;
        }
        if (r.leftoverCount != 0) {
            message = "leftover count";
            return false;
        }
        for (int i = 0; i < g.edgeCount(); ++i) {
            const Edge& e = g.edge(i);
            if (pos[e.from] < 0 || pos[e.to] < 0 || pos[e.from] >= pos[e.to]) {
                message = "edge order";
                return false;
            }
        }
    } else {
        if (r.orderCount >= g.vertexCount()) {
            message = "order count";
            return false;
        }
        if (r.leftoverCount != g.vertexCount() - r.orderCount) {
            message = "leftover count";
            return false;
        }
        bool inLeft[Limits::MAX_V] = {};
        for (int i = 0; i < r.leftoverCount; ++i) {
            const int v = r.leftover[i];
            if (v < 0 || v >= g.vertexCount() || inLeft[v] || inOrder[v]) {
                message = "leftover value";
                return false;
            }
            inLeft[v] = true;
        }
        for (int i = 0; i < r.leftoverCount; ++i) {
            const int v = r.leftover[i];
            bool found = false;
            for (int j = 0; j < g.edgeCount(); ++j) {
                const Edge& e = g.edge(j);
                if (e.directed && e.to == v && e.from != v && inLeft[e.from]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                message = "leftover in edge";
                return false;
            }
        }
    }
    message = "ok";
    return true;
}

bool Validator::checkBipartite(const Graph& g, const BipartiteResult& r,
                               std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (anyDirectedEdge(g)) {
        message = "directed edge";
        return false;
    }
    if (r.isBipartite) {
        for (int v = 0; v < g.vertexCount(); ++v) {
            if (r.color[v] != 0 && r.color[v] != 1) {
                message = "color range";
                return false;
            }
        }
        for (int i = 0; i < g.edgeCount(); ++i) {
            const Edge& e = g.edge(i);
            if (r.color[e.from] == r.color[e.to]) {
                message = "equal color edge";
                return false;
            }
        }
        message = "ok";
        return true;
    }
    if (r.conflictEdge < 0 || r.conflictEdge >= g.edgeCount()) {
        message = "conflict edge";
        return false;
    }
    const Edge& conflict = g.edge(r.conflictEdge);
    if (r.color[conflict.from] != 0 && r.color[conflict.from] != 1) {
        message = "conflict colors";
        return false;
    }
    if (r.color[conflict.from] != r.color[conflict.to]) {
        message = "conflict colors";
        return false;
    }
    if (r.oddCycleLen < 3 || r.oddCycleLen > g.vertexCount() ||
        r.oddCycleLen % 2 == 0) {
        message = "odd len";
        return false;
    }
    for (int i = 0; i < r.oddCycleLen; ++i) {
        const int a = r.oddCycle[i];
        const int b = r.oddCycle[(i + 1) % r.oddCycleLen];
        if (a < 0 || a >= g.vertexCount() || b < 0 || b >= g.vertexCount()) {
            message = "odd cycle vertex";
            return false;
        }
        bool found = false;
        for (int j = 0; j < g.edgeCount(); ++j) {
            const Edge& e = g.edge(j);
            if ((e.from == a && e.to == b) || (e.from == b && e.to == a)) {
                found = true;
                break;
            }
        }
        if (!found) {
            message = "odd cycle edge";
            return false;
        }
    }
    message = "ok";
    return true;
}
