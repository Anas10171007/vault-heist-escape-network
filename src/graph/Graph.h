#pragma once
#include <string>

struct Limits {
    static constexpr int MAX_V = 16;
    static constexpr int MAX_E = 32;
    static constexpr int NONE = -1;
    static constexpr int INF = 1000000000;
    static constexpr int NO_EDGE = -2000000000;
};

struct Vertex {
    int id;
    std::string label;
    int x;
    int y;
};

struct Edge {
    int id;
    int from;
    int to;
    int weight;
    int capacity;
    bool directed;
    int heat;
};

class Graph {
public:
    void init();
    int addVertex(const std::string& label, int x, int y);
    int addEdge(int from, int to, int weight, int capacity, bool directed, int heat);
    int vertexCount() const;
    int edgeCount() const;
    const Vertex& vertex(int i) const;
    const Edge& edge(int i) const;
    int degree(int v) const;
    int inDegree(int v) const;
    int outDegree(int v) const;
    int adjCount(int v) const;
    int adjEdge(int v, int k) const;
    int other(int edgeId, int v) const;
    void toMatrix(int out[Limits::MAX_V][Limits::MAX_V]) const;
    int toEdgeList(int* from, int* to, int* weight) const;
    void copyWithout(int skipVertex, int skipEdge, Graph& out) const;
private:
    Vertex verts[Limits::MAX_V];
    Edge edges[Limits::MAX_E];
    int adj[Limits::MAX_V][Limits::MAX_E];
    int adjN[Limits::MAX_V];
    int vCount = 0;
    int eCount = 0;
};