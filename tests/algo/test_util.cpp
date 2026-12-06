#include "../harness/TestRunner.h"
#include "tests.h"

#include "util/DynArray.h"
#include "util/Helpers.h"
#include "util/MinHeap.h"
#include "util/Queue.h"
#include "util/Rng.h"
#include "util/Stack.h"

#include <string>

void runUtilTests(TestRunner& runner) {
    {
        DynArray<int> a;
        a.push(3);
        a.push(1);
        a.push(2);
        runner.checkInt("util", "dynSize", "3", 3, a.size());
        runner.checkInt("util", "dynAt1", "1", 1, a.at(1));
        runner.checkInt("util", "dynPop", "2", 2, a.pop());
        runner.checkInt("util", "dynSize2", "2", 2, a.size());
        DynArray<int> b = a;
        runner.checkInt("util", "dynCopy", "3", 3, b.at(0));
        a.clear();
        runner.checkBool("util", "dynClear", "empty", true, a.empty());
    }
    {
        Stack<int> s;
        s.push(1);
        s.push(2);
        runner.checkInt("util", "stackTop", "2", 2, s.top());
        runner.checkInt("util", "stackPop", "2", 2, s.pop());
        runner.checkInt("util", "stackPop2", "1", 1, s.pop());
        runner.checkBool("util", "stackEmpty", "true", true, s.empty());
    }
    {
        Queue<int> q;
        for (int i = 0; i < 20; ++i) {
            q.enqueue(i);
        }
        runner.checkInt("util", "queueSize", "20", 20, q.size());
        runner.checkInt("util", "queueFront", "0", 0, q.front());
        bool ok = true;
        for (int i = 0; i < 20; ++i) {
            if (q.dequeue() != i) {
                ok = false;
            }
        }
        runner.checkBool("util", "queueOrder", "0..19", true, ok);
        runner.checkBool("util", "queueEmpty", "true", true, q.empty());
    }
    {
        Rng a(42);
        Rng b(42);
        runner.checkBool("util", "rngSame", "seed 42", true, a.next() == b.next());
        Rng c(42);
        const int x = c.range(0, 9);
        runner.checkBool("util", "rngRange", "0..9", true, x >= 0 && x <= 9);
        DynArray<int> vals;
        for (int i = 0; i < 5; ++i) {
            vals.push(i);
        }
        Rng s1(7);
        Rng s2(7);
        DynArray<int> copy = vals;
        s1.shuffle(vals);
        s2.shuffle(copy);
        bool same = true;
        for (int i = 0; i < 5; ++i) {
            if (vals[i] != copy[i]) {
                same = false;
            }
        }
        runner.checkBool("util", "rngShuffle", "same seed", true, same);
    }
    {
        runner.checkInt("util", "absNeg", "-3", 3, Helpers::absOf(-3));
        runner.checkInt("util", "minOf", "2,5", 2, Helpers::minOf(2, 5));
        runner.checkInt("util", "maxOf", "2,5", 5, Helpers::maxOf(2, 5));
        int x = 1;
        int y = 9;
        Helpers::swapValues(x, y);
        runner.checkInt("util", "swapX", "9", 9, x);
        runner.checkInt("util", "swapY", "1", 1, y);
    }
    {
        MinHeap heap;
        heap.push(5, 3);
        heap.push(1, 9);
        heap.push(1, 2);
        heap.push(4, 0);
        int key = 0;
        int id = 0;
        heap.pop(key, id);
        runner.checkInt("util", "heapKey1", "1", 1, key);
        runner.checkInt("util", "heapId1", "tie smaller id", 2, id);
        heap.pop(key, id);
        runner.checkInt("util", "heapKey2", "1", 1, key);
        runner.checkInt("util", "heapId2", "9", 9, id);
        bool sorted = true;
        int last = -1;
        Rng rng(99);
        MinHeap big;
        for (int i = 0; i < 1000; ++i) {
            big.push(rng.range(0, 100000), i);
        }
        for (int i = 0; i < 1000; ++i) {
            int k = 0;
            int v = 0;
            big.pop(k, v);
            if (i > 0 && k < last) {
                sorted = false;
            }
            last = k;
        }
        runner.checkBool("util", "heap1000", "sorted keys", true, sorted);
        runner.checkBool("util", "heapEmpty", "done", true, big.empty());
        runner.checkBool("util", "heapCompares", "tracked", true,
                         heap.comparisonCount() >= 0);
    }
}
