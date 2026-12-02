#include "../harness/TestRunner.h"
#include "graph/Graph.h"
#include "algo/Trace.h"
#include "game/MissionApi.h"
#include "game/ScoreManager.h"

static void graphTests(TestRunner& r) {
    Graph g;
    g.init();
    r.checkInt("graph", "addV0", "A", 0, g.addVertex("A", 10, 10));
    g.addVertex("B", 20, 10);
    g.addVertex("C", 30, 10);
    r.checkInt("graph", "addV3", "D", 3, g.addVertex("D", 40, 10));
    r.checkInt("graph", "addE0", "0-1 w4", 0, g.addEdge(0, 1, 4, 0, false, 0));
    r.checkInt("graph", "addE1", "1-2 w2", 1, g.addEdge(1, 2, 2, 0, false, 0));
    r.checkInt("graph", "addE2", "0-2 w7", 2, g.addEdge(0, 2, 7, 0, false, 0));
    r.checkInt("graph", "addE3", "2>3 w5", 3, g.addEdge(2, 3, 5, 0, true, 0));
    r.checkInt("graph", "vCount", "4 vertices", 4, g.vertexCount());
    r.checkInt("graph", "eCount", "4 edges", 4, g.edgeCount());
    r.checkInt("graph", "degree0", "v0", 2, g.degree(0));
    r.checkInt("graph", "degree2", "v2", 3, g.degree(2));
    r.checkInt("graph", "degree3", "v3 directed in", 1, g.degree(3));
    r.checkInt("graph", "outDeg2", "v2", 3, g.outDegree(2));
    r.checkInt("graph", "inDeg2", "v2", 2, g.inDegree(2));
    r.checkInt("graph", "inDeg3", "v3", 1, g.inDegree(3));
    r.checkInt("graph", "outDeg3", "v3", 0, g.outDegree(3));
    r.checkInt("graph", "adjCount0", "v0", 2, g.adjCount(0));
    r.checkInt("graph", "adjCount3", "directed not at target", 0, g.adjCount(3));
    r.checkInt("graph", "adjOrder0", "adjEdge(0,0)", 0, g.adjEdge(0, 0));
    r.checkInt("graph", "adjOrder1", "adjEdge(0,1)", 2, g.adjEdge(0, 1));
    r.checkInt("graph", "adjBad", "adjEdge(0,5)", -1, g.adjEdge(0, 5));
    r.checkInt("graph", "other01", "other(0,0)", 1, g.other(0, 0));
    r.checkInt("graph", "other10", "other(0,1)", 0, g.other(0, 1));
    r.checkInt("graph", "otherNone", "other(0,3)", -1, g.other(0, 3));
    r.checkInt("graph", "badEdge", "to=9", -1, g.addEdge(0, 9, 1, 0, false, 0));
    r.checkInt("graph", "selfLoop", "0-0", -1, g.addEdge(0, 0, 1, 0, false, 0));
    r.checkInt("graph", "edgeCountSame", "after rejects", 4, g.edgeCount());
    int m[Limits::MAX_V][Limits::MAX_V];
    g.toMatrix(m);
    r.checkInt("graph", "matrix01", "m[0][1]", 4, m[0][1]);
    r.checkInt("graph", "matrix10", "m[1][0]", 4, m[1][0]);
    r.checkInt("graph", "matrix23", "m[2][3]", 5, m[2][3]);
    r.checkBool("graph", "matrix32", "m[3][2] none", true, m[3][2] == Limits::NO_EDGE);
    r.checkBool("graph", "matrix03", "m[0][3] none", true, m[0][3] == Limits::NO_EDGE);
    int f[Limits::MAX_E];
    int t[Limits::MAX_E];
    int w[Limits::MAX_E];
    r.checkInt("graph", "edgeListN", "count", 4, g.toEdgeList(f, t, w));
    r.checkInt("graph", "edgeListFrom", "e3 from", 2, f[3]);
    r.checkInt("graph", "edgeListTo", "e3 to", 3, t[3]);
    r.checkInt("graph", "edgeListW", "e3 weight", 5, w[3]);
    Graph h;
    g.copyWithout(1, -1, h);
    r.checkInt("graph", "cwVertexKept", "skip v1", 4, h.vertexCount());
    r.checkInt("graph", "cwEdges", "skip v1", 2, h.edgeCount());
    r.checkInt("graph", "cwRenumber", "old e2 is new e0 weight", 7, h.edge(0).weight);
    r.checkInt("graph", "cwIsolated", "v1 degree", 0, h.degree(1));
    g.copyWithout(-1, 2, h);
    r.checkInt("graph", "cwSkipEdge", "skip e2", 3, h.edgeCount());
    g.copyWithout(-1, -1, h);
    r.checkInt("graph", "cwNone", "skip nothing", 4, h.edgeCount());
    Graph big;
    big.init();
    int last = 0;
    for (int i = 0; i < 17; i++) {
        last = big.addVertex("V", i, i);
    }
    r.checkInt("graph", "vertexCap", "17th vertex", -1, last);
    int edgeLast = 0;
    for (int i = 0; i < 16; i++) {
        big.addEdge(i, (i + 1) % 16, 1, 0, false, 0);
    }
    for (int i = 0; i < 16; i++) {
        big.addEdge(i, (i + 2) % 16, 1, 0, false, 0);
    }
    edgeLast = big.addEdge(0, 5, 1, 0, false, 0);
    r.checkInt("graph", "edgeCap", "33rd edge", -1, edgeLast);
    r.checkInt("graph", "edgeCount32", "full", 32, big.edgeCount());
    big.init();
    r.checkInt("graph", "initReset", "after init", 0, big.vertexCount());
}

static void traceTests(TestRunner& r) {
    Trace* t = new Trace();
    t->append(StepKind::VISIT, 1, 2, 3, 4, "a");
    t->append(StepKind::DONE, 0, 0, 0, 0, "b");
    r.checkInt("trace", "size2", "2 appends", 2, t->size());
    r.checkInt("trace", "kind", "at(0).kind", StepKind::VISIT, t->at(0).kind);
    r.checkInt("trace", "fieldC", "at(0).c", 3, t->at(0).c);
        r.checkStr("trace", "text", "at(1).text", "b", t->at(1).text.c_str());
    t->setRecord(false);
    t->append(StepKind::VISIT, 0, 0, 0, 0, "x");
    r.checkInt("trace", "recordOff", "no append", 2, t->size());
    t->setRecord(true);
    t->clear();
    r.checkInt("trace", "clear", "size", 0, t->size());
    for (int i = 0; i < Trace::MAX_STEPS + 1; i++) {
        t->append(StepKind::VISIT, i, 0, 0, 0, "");
    }
    r.checkInt("trace", "capSize", "2001 appends", Trace::MAX_STEPS, t->size());
    r.checkBool("trace", "overflow", "flag", true, t->overflowed());
    delete t;
}

static void scoreTests(TestRunner& r) {
    ScoreManager s;
    s.init(ScoreMode::ROUTE, 10, 3, 1);
    r.checkInt("score", "capEven", "ref 10", 17, s.capacity());
    s.init(ScoreMode::ROUTE, 7, 3, 1);
    r.checkInt("score", "capOdd", "ref 7", 13, s.capacity());
    s.init(ScoreMode::ROUTE, 10, 3, 1);
    r.checkInt("score", "route3", "cost 10", 3, s.stars(true, 10));
    r.checkInt("score", "route2", "cost 12", 2, s.stars(true, 12));
    r.checkInt("score", "route1", "cost 13", 1, s.stars(true, 13));
    r.checkInt("score", "routeInvalid", "invalid", 0, s.stars(false, 10));
    s.addMistake();
    r.checkInt("score", "mistakes1", "count", 1, s.mistakes());
    r.checkInt("score", "mistakeHeat", "penalty 1", 1, s.heat());
    r.checkInt("score", "route2mistake", "cost 10, 1 mistake", 2, s.stars(true, 10));
    s.addMistake();
    r.checkInt("score", "route1mistakes", "cost 10, 2 mistakes", 1, s.stars(true, 10));
    s.init(ScoreMode::ROUTE, 10, 3, 1);
    s.addRouteHeat(17);
    r.checkBool("score", "routeFailed", "heat=capacity", true, s.isFailed());
    r.checkInt("score", "routeFailedStars", "failed", 0, s.stars(true, 10));
    s.init(ScoreMode::SELECTION, 0, 3, 1);
    r.checkInt("score", "sel3", "0 mistakes", 3, s.stars(true, 0));
    s.addMistake();
    r.checkInt("score", "sel2", "1 mistake", 2, s.stars(true, 0));
    s.addMistake();
    r.checkInt("score", "sel1", "2 mistakes", 1, s.stars(true, 0));
    s.addMistake();
    r.checkBool("score", "selFailed", "3 of 3", true, s.isFailed());
    r.checkInt("score", "sel0", "failed", 0, s.stars(true, 0));
    r.checkInt("score", "selNoHeat", "selection heat", 0, s.heat());
}

static void viewTests(TestRunner& r) {
    LevelView* v = new LevelView();
    v->vertexCount = 3;
    v->status = MissionStatus::FAILED;
    v->sections[0].lineCount = 5;
    v->message = "x";
    v->clear();
    r.checkInt("view", "vertexCount", "cleared", 0, v->vertexCount);
    r.checkInt("view", "status", "cleared", MissionStatus::PLAYING, v->status);
    r.checkInt("view", "lineCount", "cleared", 0, v->sections[0].lineCount);
    r.checkInt("view", "highlight", "cleared", -1, v->sections[0].highlightLine);
        r.checkStr("view", "message", "cleared", "", v->message.c_str());
    delete v;
}

void runCoreTests(TestRunner& runner) {
    graphTests(runner);
    traceTests(runner);
    scoreTests(runner);
    viewTests(runner);
}