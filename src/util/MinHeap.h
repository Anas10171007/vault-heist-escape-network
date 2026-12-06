#pragma once
#include "util/DynArray.h"
#include "util/Helpers.h"

// Binary min-heap of (key, id). Ties broken by smaller id.
// Decrease-key: push a fresh entry; callers skip stale pops.
class MinHeap {
public:
    MinHeap() : comparisons(0) {
    }

    void push(int key, int id) {
        Entry e;
        e.key = key;
        e.id = id;
        items.push(e);
        siftUp(items.size() - 1);
    }

    bool empty() const {
        return items.empty();
    }

    int size() const {
        return items.size();
    }

    void pop(int& key, int& id) {
        key = items[0].key;
        id = items[0].id;
        items[0] = items[items.size() - 1];
        items.pop();
        if (!items.empty()) {
            siftDown(0);
        }
    }

    int comparisonCount() const {
        return comparisons;
    }

    void clear() {
        items.clear();
        comparisons = 0;
    }

private:
    struct Entry {
        int key;
        int id;
        Entry() : key(0), id(0) {
        }
    };

    DynArray<Entry> items;
    int comparisons;

    bool less(int a, int b) {
        ++comparisons;
        if (items[a].key != items[b].key) {
            return items[a].key < items[b].key;
        }
        return items[a].id < items[b].id;
    }

    void siftUp(int i) {
        while (i > 0) {
            const int parent = (i - 1) / 2;
            if (!less(i, parent)) {
                break;
            }
            Helpers::swapValues(items[i], items[parent]);
            i = parent;
        }
    }

    void siftDown(int i) {
        while (true) {
            const int left = 2 * i + 1;
            if (left >= items.size()) {
                break;
            }
            const int right = left + 1;
            int child = left;
            if (right < items.size() && less(right, left)) {
                child = right;
            }
            if (!less(child, i)) {
                break;
            }
            Helpers::swapValues(items[i], items[child]);
            i = child;
        }
    }
};
