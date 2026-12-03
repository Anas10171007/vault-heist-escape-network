#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <cstdio>
#include <string>

struct Text {
    static std::string ints(const int* values, int count) {
        std::string out;
        char buffer[32];
        for (int i = 0; i < count; ++i) {
            if (i > 0) {
                out += ',';
            }
            std::snprintf(buffer, sizeof(buffer), "%d", values[i]);
            out += buffer;
        }
        return out;
    }
};

struct Fixtures {
    static void g1(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(0, 2, 1, 0, false, 0);
        g.addEdge(1, 3, 1, 0, false, 0);
        g.addEdge(2, 3, 1, 0, false, 0);
        g.addEdge(3, 4, 1, 0, false, 0);
    }

    static void g1Isolated(Graph& g) {
        g1(g);
        g.addVertex("I", 0, 0);
    }

    static void single(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
    }

    static void directedDiamond(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, true, 0);
        g.addEdge(0, 2, 1, 0, true, 0);
        g.addEdge(2, 3, 1, 0, true, 0);
        g.addEdge(3, 1, 1, 0, true, 0);
    }

    static void components7(Graph& g) {
        g.init();
        for (int i = 0; i < 7; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(3, 4, 1, 0, false, 0);
    }

    static void tree3(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(1, 3, 1, 0, false, 0);
    }

    static void triangle(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 0, 1, 0, false, 0);
    }

    static void parallel(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(0, 1, 2, 0, false, 0);
    }

    static void bfGraph(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 6, 0, true, 0);
        g.addEdge(0, 2, 7, 0, true, 0);
        g.addEdge(1, 2, -4, 0, true, 0);
        g.addEdge(2, 3, 3, 0, true, 0);
    }

    static void bfNegative(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, true, 0);
        g.addEdge(1, 2, -2, 0, true, 0);
        g.addEdge(2, 1, -2, 0, true, 0);
        g.addEdge(2, 3, 1, 0, true, 0);
    }

    static void bfUnreachable(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 2, 0, true, 0);
        g.addEdge(2, 3, -1, 0, true, 0);
        g.addEdge(3, 2, -1, 0, true, 0);
    }

    static void bfChain(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, true, 0);
        g.addEdge(1, 2, 1, 0, true, 0);
        g.addEdge(2, 3, 1, 0, true, 0);
    }

    static void kahnDag(Graph& g) {
        g.init();
        for (int i = 0; i < 6; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(5, 2, 1, 0, true, 0);
        g.addEdge(5, 0, 1, 0, true, 0);
        g.addEdge(4, 0, 1, 0, true, 0);
        g.addEdge(4, 1, 1, 0, true, 0);
        g.addEdge(2, 3, 1, 0, true, 0);
        g.addEdge(3, 1, 1, 0, true, 0);
    }

    static void kahnCycle(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(3, 0, 1, 0, true, 0);
        g.addEdge(0, 1, 1, 0, true, 0);
        g.addEdge(1, 2, 1, 0, true, 0);
        g.addEdge(2, 0, 1, 0, true, 0);
    }

    static void cycle4(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 3, 1, 0, false, 0);
        g.addEdge(3, 0, 1, 0, false, 0);
    }

    static void path3(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
    }

    static void trianglePlus(Graph& g) {
        triangle(g);
        g.addVertex("V", 3, 3);
        g.addVertex("V", 4, 4);
        g.addEdge(3, 4, 1, 0, false, 0);
    }

    static void isolatedEdge(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(3, 4, 1, 0, false, 0);
    }

    static void directedEdge(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 1, 0, true, 0);
    }

    static void undirectedEdge(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 1, 0, false, 0);
    }
};

struct Check {
    static void traversal(TestRunner& r, const char* name, const Graph& g,
                          int source, const TraversalResult& res) {
        std::string message;
        const bool ok = Validator::checkTraversal(g, source, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }

    static void components(TestRunner& r, const char* name, const Graph& g,
                           const ComponentsResult& res) {
        std::string message;
        const bool ok = Validator::checkComponents(g, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }

    static void cycle(TestRunner& r, const char* name, const Graph& g,
                      const CycleResult& res) {
        std::string message;
        const bool ok = Validator::checkCycle(g, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }

    static void path(TestRunner& r, const char* name, const Graph& g,
                     int source, const PathResult& res) {
        std::string message;
        const bool ok = Validator::checkShortestPath(g, source, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }

    static void topo(TestRunner& r, const char* name, const Graph& g,
                     const TopoResult& res) {
        std::string message;
        const bool ok = Validator::checkTopo(g, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }

    static void bipartite(TestRunner& r, const char* name, const Graph& g,
                          const BipartiteResult& res) {
        std::string message;
        const bool ok = Validator::checkBipartite(g, res, message);
        r.checkBool("algoA", name, "validator", true, ok);
    }
};

void runAlgoATests(TestRunner& runner) {
    Trace* t = new Trace();
    {
        Graph g;
        Fixtures::g1(g);
        TraversalResult bfs;
        t->clear();
        const int err = Algo::bfs(g, 0, bfs, *t);
        runner.checkInt("algoA", "bfsG1Error", "source 0", ErrorCode::OK, err);
        runner.checkInt("algoA", "bfsG1Count", "source 0", 5, bfs.orderCount);
        runner.checkStr("algoA", "bfsG1Order", "source 0", "0,1,2,3,4",
                        Text::ints(bfs.order, bfs.orderCount).c_str());
        runner.checkStr("algoA", "bfsG1Dist", "source 0", "0,1,1,2,3",
                        Text::ints(bfs.dist, 5).c_str());
        runner.checkInt("algoA", "bfsG1Parent1", "v1", 0, bfs.parent[1]);
        runner.checkInt("algoA", "bfsG1Parent2", "v2", 0, bfs.parent[2]);
        runner.checkInt("algoA", "bfsG1Parent3", "v3", 1, bfs.parent[3]);
        runner.checkInt("algoA", "bfsG1Parent4", "v4", 3, bfs.parent[4]);
        Check::traversal(runner, "bfsG1Valid", g, 0, bfs);
        int enq = 0;
        int deq = 0;
        for (int i = 0; i < t->size(); ++i) {
            if (t->at(i).kind == StepKind::ENQUEUE) {
                ++enq;
            }
            if (t->at(i).kind == StepKind::DEQUEUE) {
                ++deq;
            }
        }
        runner.checkInt("algoA", "bfsTraceEnq", "G1", 5, enq);
        runner.checkInt("algoA", "bfsTraceDeq", "G1", 5, deq);

        TraversalResult dfs;
        t->clear();
        Algo::dfs(g, 0, dfs, *t);
        runner.checkStr("algoA", "dfsG1Order", "source 0", "0,1,3,2,4",
                        Text::ints(dfs.order, dfs.orderCount).c_str());
        runner.checkStr("algoA", "dfsG1Dist", "source 0", "0,1,3,2,3",
                        Text::ints(dfs.dist, 5).c_str());
        runner.checkInt("algoA", "dfsG1Parent1", "v1", 0, dfs.parent[1]);
        runner.checkInt("algoA", "dfsG1Parent3", "v3", 1, dfs.parent[3]);
        runner.checkInt("algoA", "dfsG1Parent2", "v2", 3, dfs.parent[2]);
        runner.checkInt("algoA", "dfsG1Parent4", "v4", 3, dfs.parent[4]);
        Check::traversal(runner, "dfsG1Valid", g, 0, dfs);

        TraversalResult rec;
        t->clear();
        Algo::dfsRecursive(g, 0, rec, *t);
        runner.checkStr("algoA", "dfsRecG1Order", "source 0", "0,1,3,2,4",
                        Text::ints(rec.order, rec.orderCount).c_str());
        runner.checkStr("algoA", "dfsRecG1Dist", "source 0", "0,1,3,2,3",
                        Text::ints(rec.dist, 5).c_str());
        runner.checkInt("algoA", "dfsRecG1Parent1", "v1", 0, rec.parent[1]);
        runner.checkInt("algoA", "dfsRecG1Parent3", "v3", 1, rec.parent[3]);
        runner.checkInt("algoA", "dfsRecG1Parent2", "v2", 3, rec.parent[2]);
        runner.checkInt("algoA", "dfsRecG1Parent4", "v4", 3, rec.parent[4]);
        Check::traversal(runner, "dfsRecG1Valid", g, 0, rec);

        bool sameOrder = true;
        bool sameParent = true;
        bool sameDist = true;
        for (int i = 0; i < 5; ++i) {
            if (dfs.order[i] != rec.order[i]) {
                sameOrder = false;
            }
            if (dfs.parent[i] != rec.parent[i]) {
                sameParent = false;
            }
            if (dfs.dist[i] != rec.dist[i]) {
                sameDist = false;
            }
        }
        runner.checkBool("algoA", "dfsSameOrder", "iterative vs recursive", true, sameOrder);
        runner.checkBool("algoA", "dfsSameParent", "iterative vs recursive", true, sameParent);
        runner.checkBool("algoA", "dfsSameDist", "iterative vs recursive", true, sameDist);

        TraversalResult quiet;
        t->clear();
        t->setRecord(false);
        Algo::bfs(g, 0, quiet, *t);
        runner.checkStr("algoA", "bfsQuietOrder", "record off", "0,1,2,3,4",
                        Text::ints(quiet.order, quiet.orderCount).c_str());
        runner.checkStr("algoA", "bfsQuietDist", "record off", "0,1,1,2,3",
                        Text::ints(quiet.dist, 5).c_str());
        runner.checkInt("algoA", "bfsQuietSize", "record off", 0, t->size());
        Check::traversal(runner, "bfsQuietValid", g, 0, quiet);
        t->setRecord(true);
    }
    {
        Graph g;
        Fixtures::g1Isolated(g);
        TraversalResult res;
        t->clear();
        Algo::bfs(g, 0, res, *t);
        runner.checkInt("algoA", "bfsIsolatedCount", "6 vertices", 5, res.orderCount);
        runner.checkInt("algoA", "bfsIsolatedDist5", "v5", -1, res.dist[5]);
        Check::traversal(runner, "bfsIsolatedValid", g, 0, res);
    }
    {
        Graph g;
        Fixtures::single(g);
        TraversalResult b;
        t->clear();
        Algo::bfs(g, 0, b, *t);
        runner.checkStr("algoA", "bfsSingleOrder", "single vertex", "0",
                        Text::ints(b.order, b.orderCount).c_str());
        runner.checkInt("algoA", "bfsSingleDist", "single vertex", 0, b.dist[0]);
        Check::traversal(runner, "bfsSingleValid", g, 0, b);
        TraversalResult d;
        t->clear();
        Algo::dfs(g, 0, d, *t);
        runner.checkStr("algoA", "dfsSingleOrder", "single vertex", "0",
                        Text::ints(d.order, d.orderCount).c_str());
        Check::traversal(runner, "dfsSingleValid", g, 0, d);
    }
    {
        Graph g;
        Fixtures::g1(g);
        TraversalResult res;
        t->clear();
        runner.checkInt("algoA", "bfsBadSourceNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::bfs(g, -1, res, *t));
        t->clear();
        runner.checkInt("algoA", "bfsBadSourceHigh", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::bfs(g, 99, res, *t));
        t->clear();
        runner.checkInt("algoA", "dfsBadSourceNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::dfs(g, -1, res, *t));
        t->clear();
        runner.checkInt("algoA", "dfsBadSourceHigh", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::dfs(g, 99, res, *t));
        t->clear();
        runner.checkInt("algoA", "dfsRecBadSourceNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::dfsRecursive(g, -1, res, *t));
        t->clear();
        runner.checkInt("algoA", "dfsRecBadSourceHigh", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::dfsRecursive(g, 99, res, *t));
    }
    {
        Graph g;
        Fixtures::directedDiamond(g);
        TraversalResult fromOne;
        t->clear();
        Algo::bfs(g, 1, fromOne, *t);
        runner.checkInt("algoA", "bfsDirFrom1Count", "source 1", 1, fromOne.orderCount);
        runner.checkInt("algoA", "bfsDirFrom1Dist1", "v1", 0, fromOne.dist[1]);
        runner.checkInt("algoA", "bfsDirFrom1Dist0", "v0", -1, fromOne.dist[0]);
        Check::traversal(runner, "bfsDirFrom1Valid", g, 1, fromOne);
        TraversalResult fromZero;
        t->clear();
        Algo::bfs(g, 0, fromZero, *t);
        runner.checkStr("algoA", "bfsDirFrom0Order", "source 0", "0,1,2,3",
                        Text::ints(fromZero.order, fromZero.orderCount).c_str());
        runner.checkInt("algoA", "bfsDirFrom0Dist1", "v1", 1, fromZero.dist[1]);
        runner.checkInt("algoA", "bfsDirFrom0Dist3", "v3", 2, fromZero.dist[3]);
        Check::traversal(runner, "bfsDirFrom0Valid", g, 0, fromZero);
    }
    {
        Graph g;
        Fixtures::components7(g);
        ComponentsResult res;
        t->clear();
        const int err = Algo::connectedComponents(g, res, *t);
        runner.checkInt("algoA", "compError", "7 vertices", ErrorCode::OK, err);
        runner.checkInt("algoA", "compCount", "7 vertices", 4, res.count);
        runner.checkStr("algoA", "compIds", "7 vertices", "0,0,0,1,1,2,3",
                        Text::ints(res.comp, 7).c_str());
        Check::components(runner, "compValid", g, res);
    }
    {
        Graph g;
        Fixtures::directedEdge(g);
        ComponentsResult res;
        t->clear();
        runner.checkInt("algoA", "compDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::connectedComponents(g, res, *t));
    }
    {
        Graph g;
        Fixtures::tree3(g);
        CycleResult res;
        t->clear();
        const int err = Algo::hasCycleUndirected(g, res, *t);
        runner.checkInt("algoA", "cycleTreeError", "tree", ErrorCode::OK, err);
        runner.checkBool("algoA", "cycleTreeFlag", "tree", false, res.hasCycle);
        runner.checkInt("algoA", "cycleTreeWitness", "tree", -1, res.witnessEdge);
        Check::cycle(runner, "cycleTreeValid", g, res);
    }
    {
        Graph g;
        Fixtures::triangle(g);
        CycleResult res;
        t->clear();
        Algo::hasCycleUndirected(g, res, *t);
        runner.checkBool("algoA", "cycleTriangleFlag", "triangle", true, res.hasCycle);
        runner.checkInt("algoA", "cycleTriangleWitness", "triangle", 2, res.witnessEdge);
        Check::cycle(runner, "cycleTriangleValid", g, res);
    }
    {
        Graph g;
        Fixtures::parallel(g);
        CycleResult res;
        t->clear();
        Algo::hasCycleUndirected(g, res, *t);
        runner.checkBool("algoA", "cycleParallelFlag", "parallel", true, res.hasCycle);
        runner.checkInt("algoA", "cycleParallelWitness", "parallel", 1, res.witnessEdge);
        Check::cycle(runner, "cycleParallelValid", g, res);
    }
    {
        Graph g;
        Fixtures::directedEdge(g);
        CycleResult res;
        t->clear();
        runner.checkInt("algoA", "cycleDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::hasCycleUndirected(g, res, *t));
    }
    {
        Graph g;
        Fixtures::bfGraph(g);
        PathResult res;
        t->clear();
        const int err = Algo::bellmanFord(g, 0, res, *t);
        runner.checkInt("algoA", "bfError", "source 0", ErrorCode::OK, err);
        runner.checkStr("algoA", "bfDist", "source 0", "0,6,2,5",
                        Text::ints(res.dist, 4).c_str());
        runner.checkInt("algoA", "bfParent2", "v2", 1, res.parent[2]);
        runner.checkBool("algoA", "bfNoCycle", "source 0", false, res.hasNegativeCycle);
        Check::path(runner, "bfValid", g, 0, res);
        int route[Limits::MAX_V];
        const int count = Algo::pathTo(res, 3, route);
        runner.checkInt("algoA", "bfPathCount", "target 3", 4, count);
        runner.checkStr("algoA", "bfPath", "target 3", "0,1,2,3",
                        Text::ints(route, count).c_str());
        runner.checkInt("algoA", "bfPathBadNeg", "target -1", -1,
                        Algo::pathTo(res, -1, route));
        runner.checkInt("algoA", "bfPathBadHigh", "target 99", -1,
                        Algo::pathTo(res, 99, route));
    }
    {
        Graph g;
        Fixtures::bfNegative(g);
        PathResult res;
        t->clear();
        Algo::bellmanFord(g, 0, res, *t);
        runner.checkBool("algoA", "bfNegativeFlag", "source 0", true, res.hasNegativeCycle);
        const bool onCycle = res.cycleVertex == 1 || res.cycleVertex == 2;
        runner.checkBool("algoA", "bfNegativeVertex", "source 0", true, onCycle);
        Check::path(runner, "bfNegativeValid", g, 0, res);
        int route[Limits::MAX_V];
        runner.checkInt("algoA", "bfNegativePath", "target 1", 0,
                        Algo::pathTo(res, 1, route));
    }
    {
        Graph g;
        Fixtures::bfUnreachable(g);
        PathResult res;
        t->clear();
        Algo::bellmanFord(g, 0, res, *t);
        runner.checkBool("algoA", "bfUnreachableFlag", "source 0", false, res.hasNegativeCycle);
        runner.checkInt("algoA", "bfUnreachableDist1", "v1", 2, res.dist[1]);
        runner.checkInt("algoA", "bfUnreachableDist2", "v2", Limits::INF, res.dist[2]);
        runner.checkInt("algoA", "bfUnreachableDist3", "v3", Limits::INF, res.dist[3]);
        Check::path(runner, "bfUnreachableValid", g, 0, res);
        int route[Limits::MAX_V];
        runner.checkInt("algoA", "bfUnreachablePath", "target 2", 0,
                        Algo::pathTo(res, 2, route));
    }
    {
        Graph g;
        Fixtures::bfChain(g);
        PathResult res;
        t->clear();
        Algo::bellmanFord(g, 0, res, *t);
        int passes = 0;
        for (int i = 0; i < t->size(); ++i) {
            if (t->at(i).kind == StepKind::INIT && t->at(i).a >= 1) {
                ++passes;
            }
        }
        runner.checkInt("algoA", "bfPassCount", "chain", 2, passes);
        Check::path(runner, "bfChainValid", g, 0, res);
    }
    {
        Graph g;
        Fixtures::bfGraph(g);
        PathResult res;
        t->clear();
        runner.checkInt("algoA", "bfBadSourceNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::bellmanFord(g, -1, res, *t));
        t->clear();
        runner.checkInt("algoA", "bfBadSourceHigh", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::bellmanFord(g, 99, res, *t));
    }
    {
        Graph g;
        Fixtures::kahnDag(g);
        TopoResult res;
        t->clear();
        const int err = Algo::kahn(g, res, *t);
        runner.checkInt("algoA", "kahnError", "DAG", ErrorCode::OK, err);
        runner.checkStr("algoA", "kahnOrder", "DAG", "4,5,2,0,3,1",
                        Text::ints(res.order, res.orderCount).c_str());
        runner.checkBool("algoA", "kahnNoCycle", "DAG", false, res.hasCycle);
        Check::topo(runner, "kahnDagValid", g, res);
    }
    {
        Graph g;
        Fixtures::kahnCycle(g);
        TopoResult res;
        t->clear();
        Algo::kahn(g, res, *t);
        runner.checkBool("algoA", "kahnCycleFlag", "cycle", true, res.hasCycle);
        runner.checkStr("algoA", "kahnCycleOrder", "cycle", "3",
                        Text::ints(res.order, res.orderCount).c_str());
        runner.checkStr("algoA", "kahnCycleLeft", "cycle", "0,1,2",
                        Text::ints(res.leftover, res.leftoverCount).c_str());
        Check::topo(runner, "kahnCycleValid", g, res);
    }
    {
        Graph g;
        Fixtures::undirectedEdge(g);
        TopoResult res;
        t->clear();
        runner.checkInt("algoA", "kahnUndirected", "0-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::kahn(g, res, *t));
    }
    {
        Graph g;
        Fixtures::cycle4(g);
        BipartiteResult res;
        t->clear();
        const int err = Algo::bipartite(g, res, *t);
        runner.checkInt("algoA", "bip4Error", "4-cycle", ErrorCode::OK, err);
        runner.checkBool("algoA", "bip4Flag", "4-cycle", true, res.isBipartite);
        runner.checkStr("algoA", "bip4Color", "4-cycle", "0,1,0,1",
                        Text::ints(res.color, 4).c_str());
        Check::bipartite(runner, "bip4Valid", g, res);
    }
    {
        Graph g;
        Fixtures::path3(g);
        BipartiteResult res;
        t->clear();
        Algo::bipartite(g, res, *t);
        runner.checkBool("algoA", "bipPathFlag", "path", true, res.isBipartite);
        runner.checkStr("algoA", "bipPathColor", "path", "0,1,0",
                        Text::ints(res.color, 3).c_str());
        Check::bipartite(runner, "bipPathValid", g, res);
    }
    {
        Graph g;
        Fixtures::triangle(g);
        BipartiteResult res;
        t->clear();
        Algo::bipartite(g, res, *t);
        runner.checkBool("algoA", "bipTriangleFlag", "triangle", false, res.isBipartite);
        runner.checkInt("algoA", "bipTriangleEdge", "triangle", 1, res.conflictEdge);
        runner.checkInt("algoA", "bipTriangleLen", "triangle", 3, res.oddCycleLen);
        Check::bipartite(runner, "bipTriangleValid", g, res);
    }
    {
        Graph g;
        Fixtures::trianglePlus(g);
        BipartiteResult res;
        t->clear();
        Algo::bipartite(g, res, *t);
        runner.checkBool("algoA", "bipTrianglePlusFlag", "triangle+edge", false,
                         res.isBipartite);
        runner.checkInt("algoA", "bipTrianglePlusEdge", "triangle+edge", 1,
                        res.conflictEdge);
        Check::bipartite(runner, "bipTrianglePlusValid", g, res);
    }
    {
        Graph g;
        Fixtures::isolatedEdge(g);
        BipartiteResult res;
        t->clear();
        Algo::bipartite(g, res, *t);
        runner.checkBool("algoA", "bipIsolatedFlag", "isolated+edge", true,
                         res.isBipartite);
        const bool differ = res.color[3] != res.color[4];
        runner.checkBool("algoA", "bipIsolatedColors", "v3 vs v4", true, differ);
        Check::bipartite(runner, "bipIsolatedValid", g, res);
    }
    {
        Graph g;
        Fixtures::directedEdge(g);
        BipartiteResult res;
        t->clear();
        runner.checkInt("algoA", "bipDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::bipartite(g, res, *t));
    }
    {
        Graph g;
        Fixtures::g1(g);
        TraversalResult res;
        t->clear();
        Algo::bfs(g, 0, res, *t);
        res.parentEdge[1] = 99;
        std::string message;
        const bool ok = Validator::checkTraversal(g, 0, res, message);
        runner.checkBool("algoA", "rejectTraversalEdge", "fake parent edge", false, ok);
    }
    {
        Graph g;
        Fixtures::g1(g);
        TraversalResult res;
        t->clear();
        Algo::bfs(g, 0, res, *t);
        res.order[2] = res.order[1];
        std::string message;
        const bool ok = Validator::checkTraversal(g, 0, res, message);
        runner.checkBool("algoA", "rejectTraversalRepeat", "repeat order", false, ok);
    }
    {
        Graph g;
        Fixtures::bfGraph(g);
        PathResult res;
        t->clear();
        Algo::bellmanFord(g, 0, res, *t);
        res.dist[2] = 3;
        std::string message;
        const bool ok = Validator::checkShortestPath(g, 0, res, message);
        runner.checkBool("algoA", "rejectPathDist", "dist 2=3", false, ok);
    }
    {
        Graph g;
        Fixtures::kahnDag(g);
        TopoResult res;
        t->clear();
        Algo::kahn(g, res, *t);
        const int tmp = res.order[2];
        res.order[2] = res.order[4];
        res.order[4] = tmp;
        std::string message;
        const bool ok = Validator::checkTopo(g, res, message);
        runner.checkBool("algoA", "rejectTopoOrder", "reorder 2 3", false, ok);
    }
    {
        Graph g;
        Fixtures::cycle4(g);
        BipartiteResult res;
        t->clear();
        Algo::bipartite(g, res, *t);
        res.color[1] = res.color[0];
        std::string message;
        const bool ok = Validator::checkBipartite(g, res, message);
        runner.checkBool("algoA", "rejectBipColor", "same color", false, ok);
    }
    {
        Graph g;
        Fixtures::tree3(g);
        CycleResult res;
        t->clear();
        Algo::hasCycleUndirected(g, res, *t);
        res.hasCycle = true;
        std::string message;
        const bool ok = Validator::checkCycle(g, res, message);
        runner.checkBool("algoA", "rejectCycleFlag", "flip cycle", false, ok);
    }
    {
        Graph g;
        Fixtures::components7(g);
        ComponentsResult res;
        t->clear();
        Algo::connectedComponents(g, res, *t);
        res.count = 5;
        std::string message;
        const bool ok = Validator::checkComponents(g, res, message);
        runner.checkBool("algoA", "rejectCompCount", "count 5", false, ok);
    }
    delete t;
}
