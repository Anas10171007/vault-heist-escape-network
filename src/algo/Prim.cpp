#include "algo/AlgoApi.h"

struct PrimHeap {
    static constexpr int CAP = Limits::MAX_E * 2 + Limits::MAX_V;

    int weights[CAP];
    int edges[CAP];
    int targets[CAP];
    int count;

    PrimHeap() : weights{}, edges{}, targets{}, count(0) {
    }

    bool less(int a, int b) const {
        if (weights[a] != weights[b]) {
            return weights[a] < weights[b];
        }
        return edges[a] < edges[b];
    }

    void swapAt(int a, int b) {
        int weight = weights[a];
        weights[a] = weights[b];
        weights[b] = weight;
        int edge = edges[a];
        edges[a] = edges[b];
        edges[b] = edge;
        int target = targets[a];
        targets[a] = targets[b];
        targets[b] = target;
    }

    void push(int weight, int edge, int target) {
        if (count >= CAP) {
            return;
        }
        int i = count;
        ++count;
        weights[i] = weight;
        edges[i] = edge;
        targets[i] = target;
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

    void pop(int& weight, int& edge, int& target) {
        weight = weights[0];
        edge = edges[0];
        target = targets[0];
        --count;
        if (count == 0) {
            return;
        }
        weights[0] = weights[count];
        edges[0] = edges[count];
        targets[0] = targets[count];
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
    PrimHeap heap;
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
                heap.push(g.edge(id).weight, id, target);
            }
        }
        while (!heap.empty()) {
            int weight = 0;
            int id = -1;
            int target = -1;
            heap.pop(weight, id, target);
            if (inTree[target]) {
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
                    heap.push(g.edge(nextId).weight, nextId, nextTarget);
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
