#pragma once

struct UnionFind {

    static constexpr int MAX_N = 1024;

    int parent[MAX_N];
    int sz[MAX_N];
    int n;
    int componentCount;

    UnionFind() : parent{}, sz{}, n(0), componentCount(0) {
    }

    bool init(int count);
    int find(int x);
    bool unite(int a, int b);
    bool connected(int a, int b);
    int components() const;
};
