#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <cstdio>
#include <string>

struct BText {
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

struct BFixtures {
    static void k1(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 4, 0, false, 0);
        g.addEdge(0, 2, 1, 0, false, 0);
        g.addEdge(1, 2, 2, 0, false, 0);
        g.addEdge(1, 3, 5, 0, false, 0);
        g.addEdge(2, 3, 8, 0, false, 0);
        g.addEdge(3, 4, 3, 0, false, 0);
    }

    static void triangleEqual(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 0, 1, 0, false, 0);
    }

    static void disconnected5(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 3, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(3, 4, 2, 0, false, 0);
    }

    static void single(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
    }

    static void directedPair(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 1, 2, true, 0);
    }

    static void path4(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 3, 1, 0, false, 0);
    }

    static void triangle3(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 0, 1, 0, false, 0);
    }

    static void triangleTail(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(1, 2, 1, 0, false, 0);
        g.addEdge(2, 0, 1, 0, false, 0);
        g.addEdge(2, 3, 1, 0, false, 0);
        g.addEdge(3, 4, 1, 0, false, 0);
    }

    static void parallel2(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(0, 1, 2, 0, false, 0);
    }

    static void star4(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(0, 2, 1, 0, false, 0);
        g.addEdge(0, 3, 1, 0, false, 0);
    }

    static void disconnectedTri(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(2, 3, 1, 0, false, 0);
        g.addEdge(3, 4, 1, 0, false, 0);
        g.addEdge(4, 2, 1, 0, false, 0);
    }

    static void isolatedBridge(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
    }

    static void n1(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 0, 3, true, 0);
        g.addEdge(0, 2, 0, 2, true, 0);
        g.addEdge(1, 2, 0, 1, true, 0);
        g.addEdge(1, 3, 0, 2, true, 0);
        g.addEdge(2, 3, 0, 3, true, 0);
    }

    static void n1ZeroCap(Graph& g) {
        n1(g);
        g.addEdge(1, 3, 0, 0, true, 0);
    }

    static void antiparallel(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 0, 4, true, 0);
        g.addEdge(1, 0, 0, 2, true, 0);
        g.addEdge(1, 2, 0, 3, true, 0);
    }

    static void unreachableSink(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i, i);
        }
        g.addEdge(0, 1, 0, 5, true, 0);
    }

    static void undirectedFlow(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 0, 5, false, 0);
    }

    static void negativeCapacity(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
        g.addVertex("V", 1, 1);
        g.addEdge(0, 1, 0, -1, true, 0);
    }
};

struct BCheck {
    static void mst(TestRunner& r, const char* name, const Graph& g,
                    const MstResult& res) {
        std::string message;
        const bool ok = Validator::checkMst(g, res, message);
        r.checkBool("algoB", name, "validator", true, ok);
    }

    static void bridges(TestRunner& r, const char* name, const Graph& g,
                        const BridgeResult& res) {
        std::string message;
        const bool ok = Validator::checkBridges(g, res, message);
        r.checkBool("algoB", name, "validator", true, ok);
    }

    static void flow(TestRunner& r, const char* name, const Graph& g, int source,
                     int sink, const FlowResult& res) {
        std::string message;
        const bool ok = Validator::checkFlow(g, source, sink, res, message);
        r.checkBool("algoB", name, "validator", true, ok);
    }
};

static int countKind(const Trace& trace, int kind) {
    int count = 0;
    for (int i = 0; i < trace.size(); ++i) {
        if (trace.at(i).kind == kind) {
            ++count;
        }
    }
    return count;
}

static std::string fieldSequence(const Trace& trace, int kind, int field) {
    int values[Trace::MAX_STEPS];
    int count = 0;
    for (int i = 0; i < trace.size(); ++i) {
        const Step& step = trace.at(i);
        if (step.kind != kind) {
            continue;
        }
        if (field == 1) {
            values[count] = step.a;
        } else if (field == 2) {
            values[count] = step.b;
        } else {
            values[count] = step.c;
        }
        ++count;
    }
    return BText::ints(values, count);
}

void runAlgoBTests(TestRunner& runner) {
    Trace* t = new Trace();
    {
        Graph g;
        BFixtures::k1(g);
        MstResult res;
        t->clear();
        const int err = Algo::kruskal(g, res, *t);
        runner.checkInt("algoB", "kruskalK1Error", "K1", ErrorCode::OK, err);
        runner.checkInt("algoB", "kruskalK1EdgeCount", "K1", 4, res.edgeCount);
        runner.checkStr("algoB", "kruskalK1Edges", "K1", "1,2,5,3",
                        BText::ints(res.edges, res.edgeCount).c_str());
        runner.checkInt("algoB", "kruskalK1Total", "K1", 11, res.totalWeight);
        runner.checkBool("algoB", "kruskalK1Connected", "K1", true, res.connected);
        runner.checkInt("algoB", "kruskalK1Components", "K1", 1, res.components);
        runner.checkInt("algoB", "kruskalK1Accepts", "K1", 4,
                        countKind(*t, StepKind::EDGE_ACCEPT));
        runner.checkInt("algoB", "kruskalK1Rejects", "K1", 2,
                        countKind(*t, StepKind::EDGE_REJECT));
        runner.checkInt("algoB", "kruskalK1Unions", "K1", 4,
                        countKind(*t, StepKind::UNION));
        BCheck::mst(runner, "kruskalK1Valid", g, res);

        MstResult quiet;
        t->clear();
        t->setRecord(false);
        Algo::kruskal(g, quiet, *t);
        runner.checkStr("algoB", "kruskalK1QuietEdges", "record off", "1,2,5,3",
                        BText::ints(quiet.edges, quiet.edgeCount).c_str());
        runner.checkInt("algoB", "kruskalK1QuietSize", "record off", 0, t->size());
        BCheck::mst(runner, "kruskalK1QuietValid", g, quiet);
        t->setRecord(true);
    }
    {
        Graph g;
        BFixtures::triangleEqual(g);
        MstResult res;
        t->clear();
        Algo::kruskal(g, res, *t);
        runner.checkInt("algoB", "kruskalTriangleCount", "triangle", 2,
                        res.edgeCount);
        runner.checkStr("algoB", "kruskalTriangleEdges", "triangle", "0,1",
                        BText::ints(res.edges, res.edgeCount).c_str());
        runner.checkInt("algoB", "kruskalTriangleTotal", "triangle", 2,
                        res.totalWeight);
        runner.checkInt("algoB", "kruskalTriangleRejects", "triangle", 1,
                        countKind(*t, StepKind::EDGE_REJECT));
        BCheck::mst(runner, "kruskalTriangleValid", g, res);
    }
    {
        Graph g;
        BFixtures::disconnected5(g);
        MstResult res;
        t->clear();
        Algo::kruskal(g, res, *t);
        runner.checkInt("algoB", "kruskalDiscCount", "two parts", 3, res.edgeCount);
        runner.checkStr("algoB", "kruskalDiscEdges", "two parts", "1,2,0",
                        BText::ints(res.edges, res.edgeCount).c_str());
        runner.checkInt("algoB", "kruskalDiscTotal", "two parts", 6,
                        res.totalWeight);
        runner.checkBool("algoB", "kruskalDiscConnected", "two parts", false,
                         res.connected);
        runner.checkInt("algoB", "kruskalDiscComponents", "two parts", 2,
                        res.components);
        BCheck::mst(runner, "kruskalDiscValid", g, res);
    }
    {
        Graph g;
        BFixtures::single(g);
        MstResult res;
        t->clear();
        const int err = Algo::kruskal(g, res, *t);
        runner.checkInt("algoB", "kruskalSingleError", "single", ErrorCode::OK, err);
        runner.checkInt("algoB", "kruskalSingleCount", "single", 0, res.edgeCount);
        runner.checkInt("algoB", "kruskalSingleTotal", "single", 0, res.totalWeight);
        runner.checkBool("algoB", "kruskalSingleConnected", "single", true,
                         res.connected);
        BCheck::mst(runner, "kruskalSingleValid", g, res);
    }
    {
        Graph g;
        BFixtures::directedPair(g);
        MstResult res;
        t->clear();
        runner.checkInt("algoB", "kruskalDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::kruskal(g, res, *t));
    }
    {
        Graph g;
        BFixtures::k1(g);
        MstResult res;
        t->clear();
        const int err = Algo::prim(g, 0, res, *t);
        runner.checkInt("algoB", "primK1Error", "start 0", ErrorCode::OK, err);
        runner.checkInt("algoB", "primK1EdgeCount", "start 0", 4, res.edgeCount);
        runner.checkStr("algoB", "primK1Edges", "start 0", "1,2,3,5",
                        BText::ints(res.edges, res.edgeCount).c_str());
        runner.checkInt("algoB", "primK1Total", "start 0", 11, res.totalWeight);
        runner.checkBool("algoB", "primK1Connected", "start 0", true, res.connected);
        runner.checkInt("algoB", "primK1Components", "start 0", 1, res.components);
        runner.checkInt("algoB", "primK1Accepts", "start 0", 4,
                        countKind(*t, StepKind::EDGE_ACCEPT));
        runner.checkInt("algoB", "primK1Rejects", "start 0", 2,
                        countKind(*t, StepKind::EDGE_REJECT));
        runner.checkInt("algoB", "primK1Discovers", "start 0", 5,
                        countKind(*t, StepKind::DISCOVER));
        BCheck::mst(runner, "primK1Valid", g, res);

        MstResult quiet;
        t->clear();
        t->setRecord(false);
        Algo::prim(g, 0, quiet, *t);
        runner.checkStr("algoB", "primK1QuietEdges", "record off", "1,2,3,5",
                        BText::ints(quiet.edges, quiet.edgeCount).c_str());
        runner.checkInt("algoB", "primK1QuietSize", "record off", 0, t->size());
        BCheck::mst(runner, "primK1QuietValid", g, quiet);
        t->setRecord(true);
    }
    {
        Graph g;
        BFixtures::triangleEqual(g);
        MstResult res;
        t->clear();
        Algo::prim(g, 0, res, *t);
        runner.checkInt("algoB", "primTriangleCount", "triangle", 2, res.edgeCount);
        runner.checkInt("algoB", "primTriangleTotal", "triangle", 2,
                        res.totalWeight);
        BCheck::mst(runner, "primTriangleValid", g, res);
    }
    {
        Graph g;
        BFixtures::disconnected5(g);
        MstResult res;
        t->clear();
        Algo::prim(g, 0, res, *t);
        runner.checkInt("algoB", "primDiscCount", "two parts", 3, res.edgeCount);
        runner.checkStr("algoB", "primDiscEdges", "two parts", "0,1,2",
                        BText::ints(res.edges, res.edgeCount).c_str());
        runner.checkInt("algoB", "primDiscTotal", "two parts", 6, res.totalWeight);
        runner.checkBool("algoB", "primDiscConnected", "two parts", false,
                         res.connected);
        runner.checkInt("algoB", "primDiscComponents", "two parts", 2,
                        res.components);
        BCheck::mst(runner, "primDiscValid", g, res);
    }
    {
        Graph g;
        BFixtures::single(g);
        MstResult res;
        t->clear();
        const int err = Algo::prim(g, 0, res, *t);
        runner.checkInt("algoB", "primSingleError", "single", ErrorCode::OK, err);
        runner.checkInt("algoB", "primSingleCount", "single", 0, res.edgeCount);
        runner.checkInt("algoB", "primSingleTotal", "single", 0, res.totalWeight);
        runner.checkBool("algoB", "primSingleConnected", "single", true,
                         res.connected);
        BCheck::mst(runner, "primSingleValid", g, res);
    }
    {
        Graph g;
        BFixtures::k1(g);
        MstResult res;
        t->clear();
        runner.checkInt("algoB", "primBadStartNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::prim(g, -1, res, *t));
        t->clear();
        runner.checkInt("algoB", "primBadStartHigh", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::prim(g, 99, res, *t));
    }
    {
        Graph g;
        BFixtures::directedPair(g);
        MstResult res;
        t->clear();
        runner.checkInt("algoB", "primDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::prim(g, 0, res, *t));
    }
    {
        Graph g;
        BFixtures::path4(g);
        BridgeResult res;
        t->clear();
        const int err = Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesPathError", "path", ErrorCode::OK, err);
        runner.checkInt("algoB", "bridgesPathCount", "path", 3, res.bridgeCount);
        runner.checkStr("algoB", "bridgesPathIds", "path", "0,1,2",
                        BText::ints(res.bridges, res.bridgeCount).c_str());
        runner.checkInt("algoB", "bridgesPathArtCount", "path", 2,
                        res.articulationCount);
        runner.checkStr("algoB", "bridgesPathArt", "path", "1,2",
                        BText::ints(res.articulation, res.articulationCount).c_str());
        runner.checkInt("algoB", "bridgesPathDisc0", "path", 0, res.disc[0]);
        BCheck::bridges(runner, "bridgesPathValid", g, res);
    }
    {
        Graph g;
        BFixtures::triangle3(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesTriangleCount", "triangle", 0,
                        res.bridgeCount);
        runner.checkInt("algoB", "bridgesTriangleArtCount", "triangle", 0,
                        res.articulationCount);
        BCheck::bridges(runner, "bridgesTriangleValid", g, res);
    }
    {
        Graph g;
        BFixtures::triangleTail(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesTailCount", "triangle+tail", 2,
                        res.bridgeCount);
        runner.checkStr("algoB", "bridgesTailIds", "triangle+tail", "3,4",
                        BText::ints(res.bridges, res.bridgeCount).c_str());
        runner.checkInt("algoB", "bridgesTailArtCount", "triangle+tail", 2,
                        res.articulationCount);
        runner.checkStr("algoB", "bridgesTailArt", "triangle+tail", "2,3",
                        BText::ints(res.articulation, res.articulationCount).c_str());
        BCheck::bridges(runner, "bridgesTailValid", g, res);
    }
    {
        Graph g;
        BFixtures::parallel2(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesParallelCount", "parallel", 0,
                        res.bridgeCount);
        runner.checkInt("algoB", "bridgesParallelArtCount", "parallel", 0,
                        res.articulationCount);
        BCheck::bridges(runner, "bridgesParallelValid", g, res);
    }
    {
        Graph g;
        BFixtures::star4(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesStarCount", "star", 3, res.bridgeCount);
        runner.checkStr("algoB", "bridgesStarIds", "star", "0,1,2",
                        BText::ints(res.bridges, res.bridgeCount).c_str());
        runner.checkInt("algoB", "bridgesStarArtCount", "star", 1,
                        res.articulationCount);
        runner.checkStr("algoB", "bridgesStarArt", "star", "0",
                        BText::ints(res.articulation, res.articulationCount).c_str());
        BCheck::bridges(runner, "bridgesStarValid", g, res);
    }
    {
        Graph g;
        BFixtures::disconnectedTri(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesDiscCount", "edge+triangle", 1,
                        res.bridgeCount);
        runner.checkStr("algoB", "bridgesDiscIds", "edge+triangle", "0",
                        BText::ints(res.bridges, res.bridgeCount).c_str());
        runner.checkInt("algoB", "bridgesDiscArtCount", "edge+triangle", 0,
                        res.articulationCount);
        BCheck::bridges(runner, "bridgesDiscValid", g, res);
    }
    {
        Graph g;
        BFixtures::isolatedBridge(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        runner.checkInt("algoB", "bridgesIsolatedCount", "isolated+edge", 1,
                        res.bridgeCount);
        runner.checkStr("algoB", "bridgesIsolatedIds", "isolated+edge", "0",
                        BText::ints(res.bridges, res.bridgeCount).c_str());
        runner.checkBool("algoB", "bridgesIsolatedDisc", "isolated+edge", true,
                         res.disc[2] >= 0);
        BCheck::bridges(runner, "bridgesIsolatedValid", g, res);
    }
    {
        Graph g;
        BFixtures::directedPair(g);
        BridgeResult res;
        t->clear();
        runner.checkInt("algoB", "bridgesDirected", "0>1", ErrorCode::ERR_BAD_INPUT,
                        Algo::bridges(g, res, *t));
    }
    {
        Graph g;
        BFixtures::n1(g);
        FlowResult res;
        t->clear();
        const int err = Algo::edmondsKarp(g, 0, 3, res, *t);
        runner.checkInt("algoB", "flowN1Error", "0 to 3", ErrorCode::OK, err);
        runner.checkInt("algoB", "flowN1Max", "0 to 3", 5, res.maxFlow);
        runner.checkStr("algoB", "flowN1Values", "0 to 3", "3,2,1,2,3",
                        BText::ints(res.flow, g.edgeCount()).c_str());
        runner.checkInt("algoB", "flowN1CutCount", "0 to 3", 2, res.cutCount);
        runner.checkStr("algoB", "flowN1Cuts", "0 to 3", "0,1",
                        BText::ints(res.cutEdges, res.cutCount).c_str());
        runner.checkBool("algoB", "flowN1Reach0", "0 to 3", true, res.reachable[0]);
        runner.checkBool("algoB", "flowN1Reach1", "0 to 3", false, res.reachable[1]);
        runner.checkBool("algoB", "flowN1Reach2", "0 to 3", false, res.reachable[2]);
        runner.checkBool("algoB", "flowN1Reach3", "0 to 3", false, res.reachable[3]);
        runner.checkInt("algoB", "flowN1Augments", "0 to 3", 3,
                        countKind(*t, StepKind::AUGMENT));
        runner.checkStr("algoB", "flowN1Deltas", "0 to 3", "2,2,1",
                        fieldSequence(*t, StepKind::AUGMENT, 2).c_str());
        runner.checkStr("algoB", "flowN1Totals", "0 to 3", "2,4,5",
                        fieldSequence(*t, StepKind::AUGMENT, 3).c_str());
        runner.checkInt("algoB", "flowN1Updates", "0 to 3", 7,
                        countKind(*t, StepKind::FLOW_UPDATE));
        BCheck::flow(runner, "flowN1Valid", g, 0, 3, res);

        FlowResult quiet;
        t->clear();
        t->setRecord(false);
        Algo::edmondsKarp(g, 0, 3, quiet, *t);
        runner.checkInt("algoB", "flowN1QuietMax", "record off", 5, quiet.maxFlow);
        runner.checkInt("algoB", "flowN1QuietSize", "record off", 0, t->size());
        BCheck::flow(runner, "flowN1QuietValid", g, 0, 3, quiet);
        t->setRecord(true);
    }
    {
        Graph g;
        BFixtures::n1ZeroCap(g);
        FlowResult res;
        t->clear();
        Algo::edmondsKarp(g, 0, 3, res, *t);
        runner.checkInt("algoB", "flowZeroCapMax", "zero edge", 5, res.maxFlow);
        runner.checkInt("algoB", "flowZeroCapValue", "e5", 0, res.flow[5]);
        BCheck::flow(runner, "flowZeroCapValid", g, 0, 3, res);
    }
    {
        Graph g;
        BFixtures::antiparallel(g);
        FlowResult res;
        t->clear();
        const int err = Algo::edmondsKarp(g, 0, 2, res, *t);
        runner.checkInt("algoB", "flowAntiError", "0 to 2", ErrorCode::OK, err);
        runner.checkInt("algoB", "flowAntiMax", "0 to 2", 3, res.maxFlow);
        runner.checkStr("algoB", "flowAntiValues", "0 to 2", "3,0,3",
                        BText::ints(res.flow, g.edgeCount()).c_str());
        runner.checkBool("algoB", "flowAntiReach0", "0 to 2", true, res.reachable[0]);
        runner.checkBool("algoB", "flowAntiReach1", "0 to 2", true, res.reachable[1]);
        runner.checkBool("algoB", "flowAntiReach2", "0 to 2", false, res.reachable[2]);
        runner.checkInt("algoB", "flowAntiCutCount", "0 to 2", 1, res.cutCount);
        runner.checkStr("algoB", "flowAntiCuts", "0 to 2", "2",
                        BText::ints(res.cutEdges, res.cutCount).c_str());
        BCheck::flow(runner, "flowAntiValid", g, 0, 2, res);
    }
    {
        Graph g;
        BFixtures::unreachableSink(g);
        FlowResult res;
        t->clear();
        const int err = Algo::edmondsKarp(g, 0, 2, res, *t);
        runner.checkInt("algoB", "flowUnreachError", "unreachable sink",
                        ErrorCode::OK, err);
        runner.checkInt("algoB", "flowUnreachMax", "unreachable sink", 0,
                        res.maxFlow);
        runner.checkInt("algoB", "flowUnreachCutCount", "unreachable sink", 0,
                        res.cutCount);
        runner.checkBool("algoB", "flowUnreachReach1", "unreachable sink", true,
                         res.reachable[1]);
        runner.checkBool("algoB", "flowUnreachReach2", "unreachable sink", false,
                         res.reachable[2]);
        BCheck::flow(runner, "flowUnreachValid", g, 0, 2, res);
    }
    {
        Graph g;
        BFixtures::n1(g);
        FlowResult res;
        t->clear();
        runner.checkInt("algoB", "flowSameSourceSink", "0 to 0",
                        ErrorCode::ERR_BAD_INPUT,
                        Algo::edmondsKarp(g, 0, 0, res, *t));
        t->clear();
        runner.checkInt("algoB", "flowBadSource", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::edmondsKarp(g, -1, 3, res, *t));
        t->clear();
        runner.checkInt("algoB", "flowBadSink", "99", ErrorCode::ERR_BAD_INPUT,
                        Algo::edmondsKarp(g, 0, 99, res, *t));
    }
    {
        Graph g;
        BFixtures::undirectedFlow(g);
        FlowResult res;
        t->clear();
        runner.checkInt("algoB", "flowUndirected", "0-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::edmondsKarp(g, 0, 1, res, *t));
    }
    {
        Graph g;
        BFixtures::negativeCapacity(g);
        FlowResult res;
        t->clear();
        runner.checkInt("algoB", "flowNegativeCapacity", "capacity -1",
                        ErrorCode::ERR_BAD_INPUT,
                        Algo::edmondsKarp(g, 0, 1, res, *t));
    }
    {
        Graph g;
        BFixtures::k1(g);
        MstResult res;
        t->clear();
        Algo::kruskal(g, res, *t);
        MstResult bad = res;
        bad.edges[0] = 0;
        bad.totalWeight = 14;
        std::string message;
        runner.checkBool("algoB", "rejectMstHeavier", "e1 to e0", false,
                         Validator::checkMst(g, bad, message));
        bad = res;
        bad.edges[1] = bad.edges[0];
        runner.checkBool("algoB", "rejectMstDuplicate", "duplicate edge", false,
                         Validator::checkMst(g, bad, message));
        bad = res;
        bad.totalWeight = res.totalWeight + 1;
        runner.checkBool("algoB", "rejectMstTotal", "total+1", false,
                         Validator::checkMst(g, bad, message));
        bad = res;
        bad.connected = false;
        runner.checkBool("algoB", "rejectMstConnected", "connected false", false,
                         Validator::checkMst(g, bad, message));
        bad = res;
        bad.edgeCount = 3;
        runner.checkBool("algoB", "rejectMstDropped", "drop edge", false,
                         Validator::checkMst(g, bad, message));
    }
    {
        Graph g;
        BFixtures::path4(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        BridgeResult bad = res;
        bad.bridgeCount = 2;
        std::string message;
        runner.checkBool("algoB", "rejectBridgeMissing", "drop bridge", false,
                         Validator::checkBridges(g, bad, message));
        bad = res;
        bad.articulationCount = 1;
        runner.checkBool("algoB", "rejectBridgeArticulation", "drop articulation",
                         false, Validator::checkBridges(g, bad, message));
        bad = res;
        bad.disc[0] = 1;
        runner.checkBool("algoB", "rejectBridgeDisc", "disc start", false,
                         Validator::checkBridges(g, bad, message));
    }
    {
        Graph g;
        BFixtures::triangleTail(g);
        BridgeResult res;
        t->clear();
        Algo::bridges(g, res, *t);
        BridgeResult bad = res;
        bad.bridges[bad.bridgeCount] = 0;
        ++bad.bridgeCount;
        std::string message;
        runner.checkBool("algoB", "rejectBridgeExtra", "e0 not bridge", false,
                         Validator::checkBridges(g, bad, message));
    }
    {
        Graph g;
        BFixtures::n1(g);
        FlowResult res;
        t->clear();
        Algo::edmondsKarp(g, 0, 3, res, *t);
        FlowResult bad = res;
        bad.flow[0] = 4;
        std::string message;
        runner.checkBool("algoB", "rejectFlowCapacity", "flow 4/3", false,
                         Validator::checkFlow(g, 0, 3, bad, message));
        bad = res;
        bad.flow[2] = 0;
        runner.checkBool("algoB", "rejectFlowConservation", "drop e2", false,
                         Validator::checkFlow(g, 0, 3, bad, message));
        bad = res;
        bad.maxFlow = 6;
        runner.checkBool("algoB", "rejectFlowMax", "flow 6", false,
                         Validator::checkFlow(g, 0, 3, bad, message));
        bad = res;
        bad.cutCount = 1;
        runner.checkBool("algoB", "rejectFlowCut", "missing e1", false,
                         Validator::checkFlow(g, 0, 3, bad, message));
        bad = res;
        bad.reachable[3] = true;
        runner.checkBool("algoB", "rejectFlowReach", "sink reachable", false,
                         Validator::checkFlow(g, 0, 3, bad, message));
    }
    delete t;
}
