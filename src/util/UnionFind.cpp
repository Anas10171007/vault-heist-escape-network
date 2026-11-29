#include "util/UnionFind.h"

bool UnionFind::init(int count) {
    if (count < 0 || count > MAX_N) {
        return false;
    }
    n = count;
    componentCount = count;
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
        sz[i] = 1;
    }
    return true;
}

int UnionFind::find(int x) {
    if (x < 0 || x >= n) {
        return -1;
    }
    int root = x;
    while (parent[root] != root) {
        root = parent[root];
    }
    while (parent[x] != x) {
        const int next = parent[x];
        parent[x] = root;
        x = next;
    }
    return root;
}

bool UnionFind::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra < 0 || rb < 0 || ra == rb) {
        return false;
    }
    if (sz[ra] < sz[rb]) {
        int tmp = ra;
        ra = rb;
        rb = tmp;
    }
    parent[rb] = ra;
    sz[ra] += sz[rb];
    --componentCount;
    return true;
}

bool UnionFind::connected(int a, int b) {
    const int ra = find(a);
    const int rb = find(b);
    if (ra < 0 || rb < 0) {
        return false;
    }
    return ra == rb;
}

int UnionFind::components() const {
    return componentCount;
}
