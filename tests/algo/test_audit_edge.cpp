#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <string>

namespace {

const char* SUITE = "auditEdge";

void makeVertices(Graph& g, int n) {
    g.init();
    for (int i = 0; i < n; ++i) {
        std::string label(1, static_cast<char>('A' + i));
        g.addVertex(label, 80 + i * 70, 120 + (i % 2) * 80);
    }
}

int edge(Graph& g, int from, int to, int weight, bool directed) {
    return g.addEdge(from, to, weight, 0, directed, 1);
}

int flowEdge(Graph& g, int from, int to, int capacity) {
    return g.addEdge(from, to, 0, capacity, true, 1);
}

void bfsCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    TraversalResult r;
    runner.checkInt(SUITE, "bfsEmptyError", "V=0 source=0", 1,
                    Algo::bfs(g, 0, r, *trace));
    runner.checkInt(SUITE, "bfsEmptyOrder", "V=0", 0, r.orderCount);
    runner.checkInt(SUITE, "bfsEmptyDist", "V=0", -1, r.dist[0]);

    makeVertices(g, 3);
    edge(g, 0, 1, -5, false);
    edge(g, 0, 2, 1, false);
    edge(g, 2, 1, 1, false);
    runner.checkInt(SUITE, "bfsIgnoresWeight", "weights -5,1,1", 0,
                    Algo::bfs(g, 0, r, *trace));
    runner.checkInt(SUITE, "bfsWeightOrder1", "hand order", 1, r.order[1]);
    runner.checkInt(SUITE, "bfsWeightOrder2", "hand order", 2, r.order[2]);
    runner.checkInt(SUITE, "bfsWeightDist", "one edge per layer", 1,
                    r.dist[1]);
    runner.checkInt(SUITE, "bfsWeightParentEdge", "first edge", 0,
                    r.parentEdge[1]);

    makeVertices(g, 2);
    edge(g, 0, 1, 5, false);
    edge(g, 0, 1, 2, false);
    Algo::bfs(g, 0, r, *trace);
    runner.checkInt(SUITE, "bfsParallelDist", "parallel first parent", 1,
                    r.dist[1]);
    runner.checkInt(SUITE, "bfsParallelEdge", "parent edge id", 0,
                    r.parentEdge[1]);
    delete trace;
}

void dfsCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    TraversalResult a;
    TraversalResult b;
    runner.checkInt(SUITE, "dfsEmptyIter", "V=0", 1,
                    Algo::dfs(g, 0, a, *trace));
    runner.checkInt(SUITE, "dfsEmptyRec", "V=0", 1,
                    Algo::dfsRecursive(g, 0, b, *trace));

    makeVertices(g, 5);
    edge(g, 0, 1, 1, false);
    edge(g, 1, 2, 1, false);
    edge(g, 3, 4, 1, false);
    Algo::dfs(g, 0, a, *trace);
    Algo::dfsRecursive(g, 0, b, *trace);
    runner.checkInt(SUITE, "dfsDisconnectedCount", "component of 3", 3,
                    a.orderCount);
    runner.checkInt(SUITE, "dfsDisconnectedFar", "isolated", -1, a.dist[4]);
    runner.checkInt(SUITE, "dfsSameOrder", "iterative recursive", 1,
                    a.order[2] == b.order[2] ? 1 : 0);

    makeVertices(g, 4);
    edge(g, 0, 1, 1, true);
    edge(g, 0, 2, 1, true);
    edge(g, 2, 3, 1, true);
    edge(g, 3, 1, 1, true);
    Algo::dfs(g, 1, a, *trace);
    Algo::dfsRecursive(g, 1, b, *trace);
    runner.checkInt(SUITE, "dfsDirectedOrder", "source 1 only", 1,
                    a.orderCount);
    runner.checkInt(SUITE, "dfsDirectedUnreachable", "no reverse arc", -1,
                    a.dist[2]);
    runner.checkInt(SUITE, "dfsDirectedSame", "iterative recursive", 1,
                    a.orderCount == b.orderCount ? 1 : 0);
    delete trace;
}

void componentCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    ComponentsResult c;
    runner.checkInt(SUITE, "componentsEmptyError", "V=0", 0,
                    Algo::connectedComponents(g, c, *trace));
    runner.checkInt(SUITE, "componentsEmptyCount", "V=0", 0, c.count);
    runner.checkInt(SUITE, "componentsEmptyComp", "V=0", -1, c.comp[0]);

    makeVertices(g, 1);
    Algo::connectedComponents(g, c, *trace);
    runner.checkInt(SUITE, "componentsSingleCount", "V=1", 1, c.count);
    runner.checkInt(SUITE, "componentsSingleId", "V=1", 0, c.comp[0]);

    makeVertices(g, 3);
    edge(g, 0, 1, 1, false);
    edge(g, 0, 1, 1, false);
    Algo::connectedComponents(g, c, *trace);
    runner.checkInt(SUITE, "componentsParallelCount", "parallel plus isolate",
                    2, c.count);
    runner.checkInt(SUITE, "componentsParallelComp", "isolate id", 1,
                    c.comp[2]);
    delete trace;
}

void cycleCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    CycleResult c;
    Algo::hasCycleUndirected(g, c, *trace);
    runner.checkInt(SUITE, "cycleEmpty", "V=0", 0, c.hasCycle ? 1 : 0);
    runner.checkInt(SUITE, "cycleEmptyWitness", "V=0", -1, c.witnessEdge);

    makeVertices(g, 1);
    Algo::hasCycleUndirected(g, c, *trace);
    runner.checkInt(SUITE, "cycleSingle", "V=1", 0, c.hasCycle ? 1 : 0);

    makeVertices(g, 4);
    edge(g, 0, 1, 1, false);
    edge(g, 1, 2, 1, false);
    edge(g, 2, 0, 1, false);
    Algo::hasCycleUndirected(g, c, *trace);
    runner.checkInt(SUITE, "cycleDisconnected", "triangle plus isolate", 1,
                    c.hasCycle ? 1 : 0);
    runner.checkInt(SUITE, "cycleDisconnectedWitness", "closing edge", 2,
                    c.witnessEdge);
    delete trace;
}

void dijkstraCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    PathResult r;
    runner.checkInt(SUITE, "dijkstraEmptyError", "V=0", 1,
                    Algo::dijkstra(g, 0, r, *trace));
    runner.checkInt(SUITE, "dijkstraEmptyDist", "V=0", Limits::INF,
                    r.dist[0]);
    runner.checkInt(SUITE, "dijkstraEmptyTrace", "V=0", 0, trace->size());

    makeVertices(g, 4);
    edge(g, 0, 1, 2, true);
    edge(g, 2, 3, -1, true);
    edge(g, 3, 2, -1, true);
    runner.checkInt(SUITE, "dijkstraUnreachableNegative", "negative elsewhere",
                    2, Algo::dijkstra(g, 0, r, *trace));
    runner.checkInt(SUITE, "dijkstraNoRelaxAfterError", "trace empty", 0,
                    trace->size());

    makeVertices(g, 2);
    edge(g, 0, 1, 5, false);
    edge(g, 0, 1, 2, false);
    Algo::dijkstra(g, 0, r, *trace);
    runner.checkInt(SUITE, "dijkstraParallelDist", "cheapest arc", 2,
                    r.dist[1]);
    runner.checkInt(SUITE, "dijkstraParallelEdge", "second edge", 1,
                    r.parentEdge[1]);
    runner.checkInt(SUITE, "dijkstraParallelSettled", "two vertices", 2,
                    r.settleCount);
    delete trace;
}

void bellmanFordCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    PathResult r;
    runner.checkInt(SUITE, "bfEmptyError", "V=0", 1,
                    Algo::bellmanFord(g, 0, r, *trace));

    makeVertices(g, 1);
    runner.checkInt(SUITE, "bfSingleError", "V=1", 0,
                    Algo::bellmanFord(g, 0, r, *trace));
    runner.checkInt(SUITE, "bfSingleDist", "source", 0, r.dist[0]);
    runner.checkInt(SUITE, "bfSingleCycle", "no edges", 0,
                    r.hasNegativeCycle ? 1 : 0);
    int path[2] = {-1, -1};
    runner.checkInt(SUITE, "bfSinglePath", "path length", 1,
                    Algo::pathTo(r, 0, path));
    runner.checkInt(SUITE, "bfSinglePathVertex", "source", 0, path[0]);

    makeVertices(g, 2);
    edge(g, 0, 1, -1, false);
    Algo::bellmanFord(g, 0, r, *trace);
    runner.checkInt(SUITE, "bfUndirectedNegative", "two-way relaxation", 1,
                    r.hasNegativeCycle ? 1 : 0);
    const bool onCycle = r.cycleVertex == 0 || r.cycleVertex == 1;
    runner.checkInt(SUITE, "bfUndirectedVertex", "vertex on cycle", 1,
                    onCycle ? 1 : 0);
    delete trace;
}

void kahnCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    TopoResult r;
    runner.checkInt(SUITE, "kahnEmptyError", "V=0", 0,
                    Algo::kahn(g, r, *trace));
    runner.checkInt(SUITE, "kahnEmptyOrder", "V=0", 0, r.orderCount);
    runner.checkInt(SUITE, "kahnEmptyCycle", "V=0", 0, r.hasCycle ? 1 : 0);
    runner.checkInt(SUITE, "kahnEmptyLeft", "V=0", 0, r.leftoverCount);

    makeVertices(g, 1);
    Algo::kahn(g, r, *trace);
    runner.checkInt(SUITE, "kahnSingleOrder", "V=1", 1, r.orderCount);
    runner.checkInt(SUITE, "kahnSingleVertex", "V=1", 0, r.order[0]);

    makeVertices(g, 3);
    edge(g, 0, 1, 1, true);
    Algo::kahn(g, r, *trace);
    runner.checkInt(SUITE, "kahnIsolatedCount", "isolated vertex", 3,
                    r.orderCount);
    runner.checkInt(SUITE, "kahnIsolatedOrder1", "first", 0, r.order[0]);
    runner.checkInt(SUITE, "kahnIsolatedOrder2", "isolated second", 2,
                    r.order[1]);
    runner.checkInt(SUITE, "kahnIsolatedOrder3", "last", 1, r.order[2]);
    delete trace;
}

void bipartiteCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    BipartiteResult r;
    Algo::bipartite(g, r, *trace);
    runner.checkInt(SUITE, "bipEmptyError", "V=0", 0, r.error);
    runner.checkInt(SUITE, "bipEmptyFlag", "V=0", 1, r.isBipartite ? 1 : 0);
    runner.checkInt(SUITE, "bipEmptyConflict", "V=0", -1, r.conflictEdge);
    runner.checkInt(SUITE, "bipEmptyOdd", "V=0", 0, r.oddCycleLen);

    makeVertices(g, 1);
    Algo::bipartite(g, r, *trace);
    runner.checkInt(SUITE, "bipSingleColor", "V=1", 0, r.color[0]);
    runner.checkInt(SUITE, "bipSingleFlag", "V=1", 1, r.isBipartite ? 1 : 0);

    makeVertices(g, 5);
    edge(g, 0, 1, 1, false);
    edge(g, 1, 2, 1, false);
    edge(g, 2, 3, 1, false);
    edge(g, 3, 4, 1, false);
    edge(g, 4, 0, 1, false);
    Algo::bipartite(g, r, *trace);
    runner.checkInt(SUITE, "bipFiveFlag", "5-cycle", 0, r.isBipartite ? 1 : 0);
    runner.checkInt(SUITE, "bipFiveConflict", "5-cycle", 1,
                    r.conflictEdge >= 0 ? 1 : 0);
    runner.checkInt(SUITE, "bipFiveOddLen", "5-cycle", 5, r.oddCycleLen);
    delete trace;
}

void kruskalCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    MstResult r;
    Algo::kruskal(g, r, *trace);
    runner.checkInt(SUITE, "kruskalEmptyError", "V=0", 0, r.error);
    runner.checkInt(SUITE, "kruskalEmptyEdges", "V=0", 0, r.edgeCount);
    runner.checkInt(SUITE, "kruskalEmptyTotal", "V=0", 0, r.totalWeight);
    runner.checkInt(SUITE, "kruskalEmptyConnected", "V=0", 0,
                    r.connected ? 1 : 0);

    makeVertices(g, 3);
    edge(g, 0, 1, -5, false);
    edge(g, 1, 2, 2, false);
    edge(g, 0, 2, 10, false);
    Algo::kruskal(g, r, *trace);
    runner.checkInt(SUITE, "kruskalNegativeTotal", "-5+2", -3, r.totalWeight);
    runner.checkInt(SUITE, "kruskalNegativeEdges", "two chords", 2,
                    r.edgeCount);
    runner.checkInt(SUITE, "kruskalNegativeConnected", "tree", 1,
                    r.connected ? 1 : 0);

    makeVertices(g, 2);
    edge(g, 0, 1, 5, false);
    edge(g, 0, 1, 2, false);
    Algo::kruskal(g, r, *trace);
    runner.checkInt(SUITE, "kruskalParallelTotal", "cheapest arc", 2,
                    r.totalWeight);
    runner.checkInt(SUITE, "kruskalParallelEdge", "second edge", 1,
                    r.edges[0]);
    delete trace;
}

void primCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    MstResult r;
    runner.checkInt(SUITE, "primEmptyError", "V=0 start=0", 1,
                    Algo::prim(g, 0, r, *trace));

    makeVertices(g, 3);
    edge(g, 0, 1, -5, false);
    edge(g, 1, 2, 2, false);
    edge(g, 0, 2, 10, false);
    Algo::prim(g, 0, r, *trace);
    runner.checkInt(SUITE, "primNegativeTotal", "-5+2", -3, r.totalWeight);
    runner.checkInt(SUITE, "primNegativeEdges", "two chords", 2, r.edgeCount);

    makeVertices(g, 2);
    edge(g, 0, 1, 5, false);
    edge(g, 0, 1, 2, false);
    Algo::prim(g, 0, r, *trace);
    runner.checkInt(SUITE, "primParallelTotal", "cheapest arc", 2,
                    r.totalWeight);
    runner.checkInt(SUITE, "primParallelEdge", "second edge", 1, r.edges[0]);
    delete trace;
}

void bridgeCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    BridgeResult r;
    Algo::bridges(g, r, *trace);
    runner.checkInt(SUITE, "bridgesEmptyCount", "V=0", 0, r.bridgeCount);
    runner.checkInt(SUITE, "bridgesEmptyArtic", "V=0", 0,
                    r.articulationCount);

    makeVertices(g, 1);
    Algo::bridges(g, r, *trace);
    runner.checkInt(SUITE, "bridgesSingleDisc", "V=1", 0, r.disc[0]);
    runner.checkInt(SUITE, "bridgesSingleLow", "V=1", 0, r.low[0]);

    makeVertices(g, 6);
    edge(g, 0, 1, 1, false);
    edge(g, 1, 2, 1, false);
    edge(g, 3, 4, 1, false);
    edge(g, 4, 5, 1, false);
    edge(g, 5, 3, 1, false);
    Algo::bridges(g, r, *trace);
    runner.checkInt(SUITE, "bridgesBothCount", "path plus triangle", 2,
                    r.bridgeCount);
    runner.checkInt(SUITE, "bridgesBothFirst", "edge 0", 0, r.bridges[0]);
    runner.checkInt(SUITE, "bridgesBothArtic", "middle of path", 1,
                    r.articulation[0]);
    delete trace;
}

void flowCases(TestRunner& runner) {
    Trace* trace = new Trace();
    Graph g;
    makeVertices(g, 0);
    FlowResult r;
    runner.checkInt(SUITE, "flowEmptyError", "V=0", 1,
                    Algo::edmondsKarp(g, 0, 0, r, *trace));
    runner.checkInt(SUITE, "flowEmptyValue", "V=0", 0, r.maxFlow);
    runner.checkInt(SUITE, "flowEmptyCut", "V=0", 0, r.cutCount);

    makeVertices(g, 1);
    runner.checkInt(SUITE, "flowSingleSame", "source=sink", 1,
                    Algo::edmondsKarp(g, 0, 0, r, *trace));

    makeVertices(g, 3);
    flowEdge(g, 0, 1, 2);
    flowEdge(g, 0, 1, 3);
    flowEdge(g, 1, 2, 4);
    Algo::edmondsKarp(g, 0, 2, r, *trace);
    runner.checkInt(SUITE, "flowParallelValue", "2+2 into cap4", 4,
                    r.maxFlow);
    runner.checkInt(SUITE, "flowParallelArc0", "first arc", 2, r.flow[0]);
    runner.checkInt(SUITE, "flowParallelArc1", "second arc", 2, r.flow[1]);
    runner.checkInt(SUITE, "flowParallelArc2", "sink arc", 4, r.flow[2]);
    runner.checkInt(SUITE, "flowParallelCut", "min cut size", 1, r.cutCount);
    delete trace;
}

}  // namespace

void runAuditEdgeTests(TestRunner& runner) {
    bfsCases(runner);
    dfsCases(runner);
    componentCases(runner);
    cycleCases(runner);
    dijkstraCases(runner);
    bellmanFordCases(runner);
    kahnCases(runner);
    bipartiteCases(runner);
    kruskalCases(runner);
    primCases(runner);
    bridgeCases(runner);
    flowCases(runner);
}
