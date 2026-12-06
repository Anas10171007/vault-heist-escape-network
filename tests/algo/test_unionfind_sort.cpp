#include "../harness/TestRunner.h"

#include "tests.h"

#include "util/UnionFind.h"
#include "util/Sort.h"

#include <string>
#include <cstdio>

struct SortCheck {

    static std::string text(const int* ids, int n) {
        std::string out;
        char buffer[32];
        for (int i = 0; i < n; ++i) {
            if (i > 0) {
                out += ',';
            }
            std::snprintf(buffer, 32, "%d", ids[i]);
            out += buffer;
        }
        return out;
    }

    static void lcg(int* weights, int n) {
        unsigned long x = 12345UL;
        for (int i = 0; i < n; ++i) {
            x = x * 1103515245UL + 12345UL;
            weights[i] = static_cast<int>((x >> 16) % 9UL);
        }
    }
};

void runUnionFindSortTests(TestRunner& runner) {
    {
        UnionFind uf;
        runner.checkBool("unionfind", "init5", "n=5", true, uf.init(5));
        runner.checkInt("unionfind", "count5", "n=5", 5, uf.components());
        runner.checkInt("unionfind", "find0", "find(0)", 0, uf.find(0));
        runner.checkInt("unionfind", "findNeg", "find(-1)", -1, uf.find(-1));
        runner.checkInt("unionfind", "findPast", "find(5)", -1, uf.find(5));
        runner.checkBool("unionfind", "unite01", "0,1", true, uf.unite(0, 1));
        runner.checkBool("unionfind", "unite01again", "0,1", false, uf.unite(0, 1));
        runner.checkBool("unionfind", "conn01", "0,1", true, uf.connected(0, 1));
        runner.checkInt("unionfind", "count4", "after 0-1", 4, uf.components());
        runner.checkBool("unionfind", "unite12", "1,2", true, uf.unite(1, 2));
        runner.checkBool("unionfind", "conn02", "0,2", true, uf.connected(0, 2));
        runner.checkInt("unionfind", "count3", "after 1-2", 3, uf.components());
        runner.checkBool("unionfind", "sameRoot", "find(0)==find(2)", true,
                         uf.find(0) == uf.find(2));
        runner.checkBool("unionfind", "unite23", "2,3", true, uf.unite(2, 3));
        runner.checkBool("unionfind", "unite34", "3,4", true, uf.unite(3, 4));
        runner.checkInt("unionfind", "chainRoot", "find(4)", 0, uf.find(4));
        runner.checkBool("unionfind", "chainSame", "find(4)==find(0)", true,
                         uf.find(4) == uf.find(0));
        runner.checkInt("unionfind", "count1", "after chain", 1, uf.components());
        runner.checkBool("unionfind", "conn04", "0,4", true, uf.connected(0, 4));
    }
    {
        UnionFind uf;
        runner.checkBool("unionfind", "init0", "n=0", true, uf.init(0));
        runner.checkInt("unionfind", "count0", "n=0", 0, uf.components());
        runner.checkInt("unionfind", "find0empty", "find(0)", -1, uf.find(0));
        runner.checkBool("unionfind", "unite00empty", "0,0", false, uf.unite(0, 0));
    }
    {
        UnionFind uf;
        runner.checkBool("unionfind", "init1", "n=1", true, uf.init(1));
        runner.checkInt("unionfind", "count1only", "n=1", 1, uf.components());
        runner.checkBool("unionfind", "unite00one", "0,0", false, uf.unite(0, 0));
        runner.checkBool("unionfind", "conn00one", "0,0", true, uf.connected(0, 0));
    }
    {
        UnionFind uf;
        runner.checkBool("unionfind", "reject1025", "n=1025", false, uf.init(1025));
        runner.checkBool("unionfind", "rejectNeg", "n=-1", false, uf.init(-1));
        runner.checkBool("unionfind", "accept1024", "n=1024", true, uf.init(1024));
        runner.checkInt("unionfind", "count1024", "n=1024", 1024, uf.components());
        runner.checkInt("unionfind", "find1023", "find(1023)", 1023, uf.find(1023));
        runner.checkBool("unionfind", "uniteInvalid", "-1,0", false, uf.unite(-1, 0));
    }
    {
        int ids[4] = {9, 8, 7, 6};
        int weights[4] = {1, 2, 3, 4};
        int scratch[4];
        Sort::mergeSortByWeight(ids, weights, scratch, 0);
        runner.checkStr("sort", "empty", "n=0", "", SortCheck::text(ids, 0).c_str());
    }
    {
        int ids[1] = {7};
        int weights[8] = {5, 5, 5, 5, 5, 5, 5, 5};
        int scratch[1];
        Sort::mergeSortByWeight(ids, weights, scratch, 1);
        runner.checkStr("sort", "single", "n=1", "7", SortCheck::text(ids, 1).c_str());
    }
    {
        int ids[4] = {0, 1, 2, 3};
        int weights[4] = {1, 2, 3, 4};
        int scratch[4];
        Sort::mergeSortByWeight(ids, weights, scratch, 4);
        runner.checkStr("sort", "sorted", "w=1,2,3,4", "0,1,2,3",
                        SortCheck::text(ids, 4).c_str());
    }
    {
        int ids[4] = {0, 1, 2, 3};
        int weights[4] = {4, 3, 2, 1};
        int scratch[4];
        Sort::mergeSortByWeight(ids, weights, scratch, 4);
        runner.checkStr("sort", "reverse", "w=4,3,2,1", "3,2,1,0",
                        SortCheck::text(ids, 4).c_str());
    }
    {
        int ids[4] = {3, 1, 4, 2};
        int weights[8] = {7, 7, 7, 7, 7, 7, 7, 7};
        int scratch[4];
        Sort::mergeSortByWeight(ids, weights, scratch, 4);
        runner.checkStr("sort", "allEqual", "w=7,7,7,7", "3,1,4,2",
                        SortCheck::text(ids, 4).c_str());
    }
    {
        int ids[6] = {0, 1, 2, 3, 4, 5};
        int weights[6] = {2, 1, 2, 1, 2, 1};
        int scratch[6];
        Sort::mergeSortByWeight(ids, weights, scratch, 6);
        runner.checkStr("sort", "duplicates", "w=2,1,2,1,2,1", "1,3,5,0,2,4",
                        SortCheck::text(ids, 6).c_str());
    }
    {
        int ids[200];
        int weights[200];
        int referenceWeights[200];
        int scratch[200];
        int reference[200];
        for (int i = 0; i < 200; ++i) {
            ids[i] = i;
            reference[i] = i;
        }
        SortCheck::lcg(weights, 200);
        for (int i = 0; i < 200; ++i) {
            referenceWeights[i] = weights[i];
        }
        Sort::mergeSortByWeight(ids, weights, scratch, 200);
        Sort::insertionSortByWeight(reference, referenceWeights, 200);
        int firstMismatch = -1;
        for (int i = 0; i < 200; ++i) {
            if (ids[i] != reference[i]) {
                firstMismatch = i;
                break;
            }
        }
        runner.checkInt("sort", "lcg200Mismatch", "n=200", -1, firstMismatch);
        runner.checkBool("sort", "lcg200Equal", "n=200", true, firstMismatch == -1);
    }
    {
        int ids[1000];
        int weights[1000];
        int referenceWeights[1000];
        int scratch[1000];
        int reference[1000];
        for (int i = 0; i < 1000; ++i) {
            ids[i] = i;
            reference[i] = i;
        }
        SortCheck::lcg(weights, 1000);
        for (int i = 0; i < 1000; ++i) {
            referenceWeights[i] = weights[i];
        }
        Sort::mergeSortByWeight(ids, weights, scratch, 1000);
        Sort::insertionSortByWeight(reference, referenceWeights, 1000);
        int firstMismatch = -1;
        for (int i = 0; i < 1000; ++i) {
            if (ids[i] != reference[i]) {
                firstMismatch = i;
                break;
            }
        }
        runner.checkInt("sort", "lcg1000Mismatch", "n=1000", -1, firstMismatch);
        runner.checkBool("sort", "lcg1000Equal", "n=1000", true, firstMismatch == -1);
    }
}
