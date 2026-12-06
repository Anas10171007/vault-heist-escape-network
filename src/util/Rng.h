#pragma once
#include "util/DynArray.h"
#include "util/Helpers.h"

class Rng {
public:
    explicit Rng(unsigned int seed) : state(seed) {
    }

    unsigned int next() {
        state = state * 1664525u + 1013904223u;
        return state;
    }

    int range(int lo, int hi) {
        if (lo > hi) {
            Helpers::swapValues(lo, hi);
        }
        const int span = hi - lo + 1;
        if (span <= 0) {
            return lo;
        }
        return lo + static_cast<int>(next() % static_cast<unsigned int>(span));
    }

    template <typename T>
    void shuffle(DynArray<T>& values) {
        for (int i = values.size() - 1; i > 0; --i) {
            const int j = range(0, i);
            Helpers::swapValues(values[i], values[j]);
        }
    }

private:
    unsigned int state;
};
