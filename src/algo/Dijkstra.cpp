#include "algo/AlgoApi.h"

struct DijkstraHeap {
    static constexpr int CAP = Limits::MAX_E * 2 + Limits::MAX_V;

    int keys[CAP];
    int verts[CAP];
    int count;

    DijkstraHeap() : keys{}, verts{}, count(0) {
    }

    bool less(int a, int b) const {
        if (keys[a] != keys[b]) {
            return keys[a] < keys[b];
        }
        return verts[a] < verts[b];
    }

    void swapAt(int a, int b) {
        int key = keys[a];
        keys[a] = keys[b];
        keys[b] = key;
        int vert = verts[a];
        verts[a] = verts[b];
        verts[b] = vert;
    }

    void push(int key, int vert) {
        if (count >= CAP) {
            return;
        }
        int i = count;
        ++count;
        keys[i] = key;
        verts[i] = vert;
        while (i > 0) {
            const int parent = (i - 1) / 2;
            if (!less(i, parent)) {
                break;
            }
            swapAt(i, parent);
            i = parent;
        }
    }

    bool empty() const {
        return count == 0;
    }

    void pop(int& key, int& vert) {
        key = keys[0];
        vert = verts[0];
        --count;
        if (count == 0) {
            return;
        }
        keys[0] = keys[count];
        verts[0] = verts[count];
        int i = 0;
        while (true) {
            const int left = 2 * i + 1;
            if (left >= count) {
                break;
            }
            const int right = left + 1;
            int child = left;
            if (right < count && less(right, left)) {
                child = right;
            }
            if (!less(child, i)) {
                break;
            }
            swapAt(i, child);
            i = child;
        }
    }
};

static void initPath(PathResult& out) {
    out.error = ErrorCode::OK;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        out.dist[i] = Limits::INF;
        out.parent[i] = -1;
        out.parentEdge[i] = -1;
        out.settleOrder[i] = -1;
    }
    out.settleCount = 0;
    out.hasNegativeCycle = false;
    out.cycleVertex = -1;
}

int Algo::dijkstra(const Graph& g, int source, PathResult& out, Trace& trace) {
    initPath(out);
    for (int i = 0; i < g.edgeCount(); ++i) {
        if (g.edge(i).weight < 0) {
            out.error = ErrorCode::ERR_NEGATIVE_WEIGHT;
            return out.error;
        }
    }
    if (source < 0 || source >= g.vertexCount()) {
        out.error = ErrorCode::ERR_BAD_INPUT;
        return out.error;
    }
    out.dist[source] = 0;
    trace.append(StepKind::INIT, 0, source, 0, 0, "");
    DijkstraHeap heap;
    heap.push(0, source);
    bool settled[Limits::MAX_V] = {};
    while (!heap.empty()) {
        int key = 0;
        int v = -1;
        heap.pop(key, v);
        if (v < 0 || v >= g.vertexCount()) {
            continue;
        }
        if (settled[v] || key != out.dist[v]) {
            continue;
        }
        settled[v] = true;
        out.settleOrder[out.settleCount] = v;
        ++out.settleCount;
        trace.append(StepKind::SETTLE, v, out.dist[v], 0, 0, "");
        const int adjCount = g.adjCount(v);
        for (int k = 0; k < adjCount; ++k) {
            const int e = g.adjEdge(v, k);
            if (e < 0) {
                continue;
            }
            const int u = g.other(e, v);
            if (u < 0) {
                continue;
            }
            if (out.dist[v] == Limits::INF) {
                continue;
            }
            const long long candidate =
                static_cast<long long>(out.dist[v]) + g.edge(e).weight;
            if (candidate < out.dist[u]) {
                out.dist[u] = static_cast<int>(candidate);
                out.parent[u] = v;
                out.parentEdge[u] = e;
                trace.append(StepKind::RELAX, e, u, out.dist[u], 0, "");
                heap.push(out.dist[u], u);
            }
        }
    }
    return out.error;
}
