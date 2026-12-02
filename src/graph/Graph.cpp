#include "graph/Graph.h"

void Graph::init() {
    vCount = 0;
    eCount = 0;
    for (int i = 0; i < Limits::MAX_V; i++) {
        adjN[i] = 0;
    }
}

int Graph::addVertex(const std::string& label, int x, int y) {
    if (vCount >= Limits::MAX_V) {
        return -1;
    }
    verts[vCount].id = vCount;
    verts[vCount].label = label;
    verts[vCount].x = x;
    verts[vCount].y = y;
    adjN[vCount] = 0;
    vCount++;
    return vCount - 1;
}

int Graph::addEdge(int from, int to, int weight, int capacity, bool directed, int heat) {
    if (from < 0 || from >= vCount || to < 0 || to >= vCount || from == to) {
        return -1;
    }
    if (eCount >= Limits::MAX_E) {
        return -1;
    }
    Edge& e = edges[eCount];
    e.id = eCount;
    e.from = from;
    e.to = to;
    e.weight = weight;
    e.capacity = capacity;
    e.directed = directed;
    e.heat = heat;
    adj[from][adjN[from]++] = eCount;
    if (!directed) {
        adj[to][adjN[to]++] = eCount;
    }
    eCount++;
    return eCount - 1;
}

int Graph::vertexCount() const {
    return vCount;
}

int Graph::edgeCount() const {
    return eCount;
}

const Vertex& Graph::vertex(int i) const {
    return verts[i];
}

const Edge& Graph::edge(int i) const {
    return edges[i];
}

int Graph::degree(int v) const {
    if (v < 0 || v >= vCount) {
        return 0;
    }
    int d = 0;
    for (int i = 0; i < eCount; i++) {
        if (edges[i].from == v || edges[i].to == v) {
            d++;
        }
    }
    return d;
}

int Graph::inDegree(int v) const {
    if (v < 0 || v >= vCount) {
        return 0;
    }
    int d = 0;
    for (int i = 0; i < eCount; i++) {
        if (edges[i].to == v || (!edges[i].directed && edges[i].from == v)) {
            d++;
        }
    }
    return d;
}

int Graph::outDegree(int v) const {
    if (v < 0 || v >= vCount) {
        return 0;
    }
    return adjN[v];
}

int Graph::adjCount(int v) const {
    if (v < 0 || v >= vCount) {
        return 0;
    }
    return adjN[v];
}

int Graph::adjEdge(int v, int k) const {
    if (v < 0 || v >= vCount || k < 0 || k >= adjN[v]) {
        return -1;
    }
    return adj[v][k];
}

int Graph::other(int edgeId, int v) const {
    if (edgeId < 0 || edgeId >= eCount) {
        return -1;
    }
    if (edges[edgeId].from == v) {
        return edges[edgeId].to;
    }
    if (edges[edgeId].to == v) {
        return edges[edgeId].from;
    }
    return -1;
}

void Graph::toMatrix(int out[Limits::MAX_V][Limits::MAX_V]) const {
    for (int i = 0; i < Limits::MAX_V; i++) {
        for (int j = 0; j < Limits::MAX_V; j++) {
            out[i][j] = Limits::NO_EDGE;
        }
    }
    for (int i = 0; i < eCount; i++) {
        const Edge& e = edges[i];
        if (out[e.from][e.to] == Limits::NO_EDGE || e.weight < out[e.from][e.to]) {
            out[e.from][e.to] = e.weight;
        }
        if (!e.directed && (out[e.to][e.from] == Limits::NO_EDGE || e.weight < out[e.to][e.from])) {
            out[e.to][e.from] = e.weight;
        }
    }
}

int Graph::toEdgeList(int* from, int* to, int* weight) const {
    for (int i = 0; i < eCount; i++) {
        from[i] = edges[i].from;
        to[i] = edges[i].to;
        weight[i] = edges[i].weight;
    }
    return eCount;
}

void Graph::copyWithout(int skipVertex, int skipEdge, Graph& out) const {
    out.init();
    for (int i = 0; i < vCount; i++) {
        out.addVertex(verts[i].label, verts[i].x, verts[i].y);
    }
    for (int i = 0; i < eCount; i++) {
        const Edge& e = edges[i];
        if (e.id == skipEdge || e.from == skipVertex || e.to == skipVertex) {
            continue;
        }
        out.addEdge(e.from, e.to, e.weight, e.capacity, e.directed, e.heat);
    }
}