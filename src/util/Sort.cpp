#include "util/Sort.h"

void Sort::mergeSortByWeight(int* ids, const int* weights, int* scratch, int n) {
    if (n <= 1) {
        return;
    }
    int width = 1;
    while (width < n) {
        for (int left = 0; left < n; left += 2 * width) {
            int mid = left + width;
            if (mid > n) {
                mid = n;
            }
            int right = left + 2 * width;
            if (right > n) {
                right = n;
            }
            int i = left;
            int j = mid;
            int k = left;
            while (i < mid && j < right) {
                if (weights[ids[j]] < weights[ids[i]]) {
                    scratch[k++] = ids[j++];
                } else {
                    scratch[k++] = ids[i++];
                }
            }
            while (i < mid) {
                scratch[k++] = ids[i++];
            }
            while (j < right) {
                scratch[k++] = ids[j++];
            }
            for (int t = left; t < right; ++t) {
                ids[t] = scratch[t];
            }
        }
        width *= 2;
    }
}

void Sort::insertionSortByWeight(int* ids, const int* weights, int n) {
    for (int i = 1; i < n; ++i) {
        const int value = ids[i];
        const int weight = weights[value];
        int j = i - 1;
        while (j >= 0 && weights[ids[j]] > weight) {
            ids[j + 1] = ids[j];
            --j;
        }
        ids[j + 1] = value;
    }
}
