#include "validate/Validator.h"

static bool anyUndirectedEdge(const Graph& g) {
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (!g.edge(i).directed) {
            return true;
        }
    }
    return false;
}

static void flowReach(const Graph& g, const int* flow, int source, bool* reach) {
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    reach[source] = true;
    q[tail++] = source;
    while (head < tail) {
        const int v = q[head++];
        for (int e = 0; e < g.edgeCount(); ++e) {
            const Edge& edge = g.edge(e);
            if (edge.from == v && edge.capacity - flow[e] > 0 && !reach[edge.to]) {
                reach[edge.to] = true;
                q[tail++] = edge.to;
            }
            if (edge.to == v && flow[e] > 0 && !reach[edge.from]) {
                reach[edge.from] = true;
                q[tail++] = edge.from;
            }
        }
    }
}

bool Validator::checkFlow(const Graph& g, int source, int sink, const FlowResult& r,
                          std::string& message) {
    if (r.error != ErrorCode::OK) {
        message = "error not ok";
        return false;
    }
    if (source < 0 || source >= g.vertexCount() || sink < 0 ||
        sink >= g.vertexCount() || source == sink) {
        message = "bad source or sink";
        return false;
    }
    if (anyUndirectedEdge(g)) {
        message = "undirected edge";
        return false;
    }
    if (r.maxFlow < 0) {
        message = "negative flow";
        return false;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (g.edge(e).capacity < 0) {
            message = "negative capacity";
            return false;
        }
        if (r.flow[e] < 0 || r.flow[e] > g.edge(e).capacity) {
            message = "capacity violation";
            return false;
        }
    }
    long long inFlow[Limits::MAX_V] = {};
    long long outFlow[Limits::MAX_V] = {};
    for (int e = 0; e < g.edgeCount(); ++e) {
        const Edge& edge = g.edge(e);
        outFlow[edge.from] += r.flow[e];
        inFlow[edge.to] += r.flow[e];
    }
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (v == source) {
            if (outFlow[v] - inFlow[v] != r.maxFlow) {
                message = "source flow";
                return false;
            }
        } else if (v == sink) {
            if (inFlow[v] - outFlow[v] != r.maxFlow) {
                message = "sink flow";
                return false;
            }
        } else if (inFlow[v] != outFlow[v]) {
            message = "conservation";
            return false;
        }
    }
    bool reach[Limits::MAX_V] = {};
    flowReach(g, r.flow, source, reach);
    for (int v = 0; v < g.vertexCount(); ++v) {
        if (r.reachable[v] != reach[v]) {
            message = "reachability";
            return false;
        }
    }
    if (reach[sink]) {
        message = "augmenting path";
        return false;
    }
    bool expectedCut[Limits::MAX_E] = {};
    int expectedCount = 0;
    long long cutCapacity = 0;
    for (int e = 0; e < g.edgeCount(); ++e) {
        const Edge& edge = g.edge(e);
        if (reach[edge.from] && !reach[edge.to]) {
            expectedCut[e] = true;
            ++expectedCount;
            cutCapacity += edge.capacity;
        }
    }
    if (cutCapacity != r.maxFlow) {
        message = "cut capacity";
        return false;
    }
    if (r.cutCount < 0 || r.cutCount > Limits::MAX_E) {
        message = "cut count";
        return false;
    }
    bool gotCut[Limits::MAX_E] = {};
    for (int i = 0; i < r.cutCount; ++i) {
        const int id = r.cutEdges[i];
        if (id < 0 || id >= g.edgeCount()) {
            message = "bad cut edge";
            return false;
        }
        if (gotCut[id]) {
            message = "duplicate cut edge";
            return false;
        }
        if (!expectedCut[id]) {
            message = "not a cut edge";
            return false;
        }
        gotCut[id] = true;
    }
    for (int e = 0; e < g.edgeCount(); ++e) {
        if (expectedCut[e] && !gotCut[e]) {
            message = "missing cut edge";
            return false;
        }
    }
    if (r.cutCount != expectedCount) {
        message = "cut count";
        return false;
    }
    message = "ok";
    return true;
}
