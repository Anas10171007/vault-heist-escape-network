#include "algo/AlgoApi.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <cstdio>
#include <string>

struct EvText {
    static std::string num(int value) {
        char buffer[32];
        std::snprintf(buffer, sizeof(buffer), "%d", value);
        return std::string(buffer);
    }

    static std::string ints(const int* values, int count) {
        std::string out;
        for (int i = 0; i < count; ++i) {
            if (i > 0) {
                out += ',';
            }
            out += num(values[i]);
        }
        return out;
    }

    static const char* boolean(bool value) {
        return value ? "true" : "false";
    }

    static const char* kindName(int kind) {
        switch (kind) {
        case StepKind::INIT:
            return "INIT";
        case StepKind::VISIT:
            return "VISIT";
        case StepKind::ENQUEUE:
            return "ENQUEUE";
        case StepKind::DEQUEUE:
            return "DEQUEUE";
        case StepKind::PUSH:
            return "PUSH";
        case StepKind::POP:
            return "POP";
        case StepKind::DISCOVER:
            return "DISCOVER";
        case StepKind::RELAX:
            return "RELAX";
        case StepKind::SETTLE:
            return "SETTLE";
        case StepKind::EDGE_ACCEPT:
            return "EDGE_ACCEPT";
        case StepKind::EDGE_REJECT:
            return "EDGE_REJECT";
        case StepKind::UNION:
            return "UNION";
        case StepKind::COLOR:
            return "COLOR";
        case StepKind::CONFLICT:
            return "CONFLICT";
        case StepKind::LOW_UPDATE:
            return "LOW_UPDATE";
        case StepKind::AUGMENT:
            return "AUGMENT";
        case StepKind::FLOW_UPDATE:
            return "FLOW_UPDATE";
        case StepKind::CUT:
            return "CUT";
        case StepKind::DONE:
            return "DONE";
        default:
            return "UNKNOWN";
        }
    }
};

static void addLabeledVertex(Graph& g, char label, int x, int y) {
    char text[2];
    text[0] = label;
    text[1] = '\0';
    g.addVertex(text, x, y);
}

static void addGraph(std::string& out, const Graph& g) {
    out += "VERTICES\n";
    for (int i = 0; i < g.vertexCount(); ++i) {
        const Vertex& v = g.vertex(i);
        out += "v" + EvText::num(i) + " label=" + v.label + " x=" +
               EvText::num(v.x) + " y=" + EvText::num(v.y) + "\n";
    }
    out += "EDGES\n";
    for (int i = 0; i < g.edgeCount(); ++i) {
        const Edge& e = g.edge(i);
        out += "e" + EvText::num(i) + " from=" + EvText::num(e.from) +
               " to=" + EvText::num(e.to) + " weight=" + EvText::num(e.weight) +
               " directed=" + EvText::boolean(e.directed) + "\n";
    }
}

static void addTrace(std::string& out, const Trace& trace) {
    out += "steps=" + EvText::num(trace.size()) + "\n";
    for (int i = 0; i < trace.size(); ++i) {
        const Step& step = trace.at(i);
        out += "step " + EvText::num(i) + " kind=" + EvText::kindName(step.kind) +
               " a=" + EvText::num(step.a) + " b=" + EvText::num(step.b) +
               " c=" + EvText::num(step.c) + " d=" + EvText::num(step.d) + "\n";
    }
}

static void addVerdict(std::string& out, const char* name, bool ok,
                       const std::string& message) {
    out += "check=" + std::string(name) + "\n";
    out += "verdict=" + std::string(EvText::boolean(ok)) + "\n";
    out += "message=" + message + "\n";
}

static bool writeFile(const char* path, const std::string& content) {
    std::FILE* file = std::fopen(path, "w");
    if (file == nullptr) {
        std::printf("error: cannot open %s\n", path);
        return false;
    }
    const size_t written = std::fwrite(content.c_str(), 1, content.size(), file);
    const bool closed = std::fclose(file) == 0;
    if (written != content.size() || !closed) {
        std::printf("error: cannot write %s\n", path);
        return false;
    }
    std::printf("wrote %s\n", path);
    return true;
}

static void buildTraversalGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 6; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 80,
                         120 + (i % 2) * 80);
    }
    g.addEdge(0, 1, 1, 0, false, 0);
    g.addEdge(0, 2, 1, 0, false, 0);
    g.addEdge(1, 3, 1, 0, false, 0);
    g.addEdge(2, 3, 1, 0, false, 0);
    g.addEdge(3, 4, 1, 0, false, 0);
}

static void buildComponentsGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 7; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 70,
                         100 + (i % 3) * 60);
    }
    g.addEdge(0, 1, 1, 0, false, 0);
    g.addEdge(1, 2, 1, 0, false, 0);
    g.addEdge(2, 0, 1, 0, false, 0);
    g.addEdge(3, 4, 1, 0, false, 0);
}

static void buildDijkstraGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 5; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 80,
                         120 + (i % 2) * 70);
    }
    g.addEdge(0, 1, 4, 0, false, 0);
    g.addEdge(0, 2, 1, 0, false, 0);
    g.addEdge(2, 1, 2, 0, false, 0);
    g.addEdge(1, 3, 1, 0, false, 0);
    g.addEdge(2, 3, 5, 0, false, 0);
}

static void buildBellmanFordGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 4; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 90,
                         120 + (i % 2) * 70);
    }
    g.addEdge(0, 1, 6, 0, true, 0);
    g.addEdge(0, 2, 7, 0, true, 0);
    g.addEdge(1, 2, -4, 0, true, 0);
    g.addEdge(2, 3, 3, 0, true, 0);
}

static void buildKahnGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 6; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 70,
                         100 + (i % 3) * 70);
    }
    g.addEdge(5, 2, 1, 0, true, 0);
    g.addEdge(5, 0, 1, 0, true, 0);
    g.addEdge(4, 0, 1, 0, true, 0);
    g.addEdge(4, 1, 1, 0, true, 0);
    g.addEdge(2, 3, 1, 0, true, 0);
    g.addEdge(3, 1, 1, 0, true, 0);
}

static void buildBipartiteGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 5; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 80,
                         100 + (i % 2) * 80);
    }
    g.addEdge(0, 1, 1, 0, false, 0);
    g.addEdge(1, 2, 1, 0, false, 0);
    g.addEdge(2, 3, 1, 0, false, 0);
    g.addEdge(3, 4, 1, 0, false, 0);
    g.addEdge(4, 0, 1, 0, false, 0);
}

static bool buildTraversalFile(bool useDfs, std::string& out) {
    Graph g;
    buildTraversalGraph(g);
    TraversalResult res;
    Trace* trace = new Trace();
    const int err = useDfs ? Algo::dfs(g, 0, res, *trace)
                           : Algo::bfs(g, 0, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "source=0\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "order=" + EvText::ints(res.order, res.orderCount) + "\n";
    out += "dist=" + EvText::ints(res.dist, g.vertexCount()) + "\n";
    out += "parent=" + EvText::ints(res.parent, g.vertexCount()) + "\n";
    out += "parentEdge=" + EvText::ints(res.parentEdge, g.vertexCount()) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkTraversal(g, 0, res, message);
    addVerdict(out, "checkTraversal", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildComponentsCycleFile(std::string& out) {
    Graph g;
    buildComponentsGraph(g);
    ComponentsResult components;
    Trace* componentTrace = new Trace();
    const int componentError = Algo::connectedComponents(g, components, *componentTrace);
    CycleResult cycle;
    Trace* cycleTrace = new Trace();
    const int cycleError = Algo::hasCycleUndirected(g, cycle, *cycleTrace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "run=connectedComponents and hasCycleUndirected\n";
    out += "\n2 INTERMEDIATE STATES\n";
    out += "COMPONENTS TRACE\n";
    addTrace(out, *componentTrace);
    out += "CYCLE TRACE\n";
    addTrace(out, *cycleTrace);
    out += "\n3 FINAL OUTPUT\n";
    out += "components.error=" + EvText::num(componentError) + "\n";
    out += "components.count=" + EvText::num(components.count) + "\n";
    out += "components.comp=" + EvText::ints(components.comp, g.vertexCount()) + "\n";
    out += "cycle.error=" + EvText::num(cycleError) + "\n";
    out += "cycle.hasCycle=" + std::string(EvText::boolean(cycle.hasCycle)) + "\n";
    out += "cycle.witnessEdge=" + EvText::num(cycle.witnessEdge) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string componentMessage;
    const bool componentOk =
        Validator::checkComponents(g, components, componentMessage);
    addVerdict(out, "checkComponents", componentOk, componentMessage);
    std::string cycleMessage;
    const bool cycleOk = Validator::checkCycle(g, cycle, cycleMessage);
    addVerdict(out, "checkCycle", cycleOk, cycleMessage);
    delete componentTrace;
    delete cycleTrace;
    return componentError == ErrorCode::OK && cycleError == ErrorCode::OK &&
           componentOk && cycleOk;
}

static bool buildDijkstraFile(std::string& out) {
    Graph g;
    buildDijkstraGraph(g);
    PathResult res;
    Trace* trace = new Trace();
    const int err = Algo::dijkstra(g, 0, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "source=0\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "dist=" + EvText::ints(res.dist, g.vertexCount()) + "\n";
    out += "parent=" + EvText::ints(res.parent, g.vertexCount()) + "\n";
    out += "parentEdge=" + EvText::ints(res.parentEdge, g.vertexCount()) + "\n";
    out += "settleOrder=" + EvText::ints(res.settleOrder, res.settleCount) + "\n";
    out += "settleCount=" + EvText::num(res.settleCount) + "\n";
    out += "hasNegativeCycle=" + std::string(EvText::boolean(res.hasNegativeCycle)) +
           "\n";
    out += "cycleVertex=" + EvText::num(res.cycleVertex) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkShortestPath(g, 0, res, message);
    addVerdict(out, "checkShortestPath", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildBellmanFordFile(std::string& out) {
    Graph g;
    buildBellmanFordGraph(g);
    PathResult res;
    Trace* trace = new Trace();
    const int err = Algo::bellmanFord(g, 0, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "source=0\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "dist=" + EvText::ints(res.dist, g.vertexCount()) + "\n";
    out += "parent=" + EvText::ints(res.parent, g.vertexCount()) + "\n";
    out += "parentEdge=" + EvText::ints(res.parentEdge, g.vertexCount()) + "\n";
    out += "settleOrder=" + EvText::ints(res.settleOrder, res.settleCount) + "\n";
    out += "settleCount=" + EvText::num(res.settleCount) + "\n";
    out += "hasNegativeCycle=" + std::string(EvText::boolean(res.hasNegativeCycle)) +
           "\n";
    out += "cycleVertex=" + EvText::num(res.cycleVertex) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkShortestPath(g, 0, res, message);
    addVerdict(out, "checkShortestPath", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildKahnFile(std::string& out) {
    Graph g;
    buildKahnGraph(g);
    TopoResult res;
    Trace* trace = new Trace();
    const int err = Algo::kahn(g, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "start=none\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "order=" + EvText::ints(res.order, res.orderCount) + "\n";
    out += "orderCount=" + EvText::num(res.orderCount) + "\n";
    out += "hasCycle=" + std::string(EvText::boolean(res.hasCycle)) + "\n";
    out += "leftover=" + EvText::ints(res.leftover, res.leftoverCount) + "\n";
    out += "leftoverCount=" + EvText::num(res.leftoverCount) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkTopo(g, res, message);
    addVerdict(out, "checkTopo", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildBipartiteFile(std::string& out) {
    Graph g;
    buildBipartiteGraph(g);
    BipartiteResult res;
    Trace* trace = new Trace();
    const int err = Algo::bipartite(g, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "start=0\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "isBipartite=" + std::string(EvText::boolean(res.isBipartite)) + "\n";
    out += "color=" + EvText::ints(res.color, g.vertexCount()) + "\n";
    out += "conflictEdge=" + EvText::num(res.conflictEdge) + "\n";
    out += "oddCycle=" + EvText::ints(res.oddCycle, res.oddCycleLen) + "\n";
    out += "oddCycleLen=" + EvText::num(res.oddCycleLen) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkBipartite(g, res, message);
    addVerdict(out, "checkBipartite", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

int main() {
    bool allOk = true;
    std::string out;
    out.clear();
    if (!buildTraversalFile(false, out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-bfs.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildTraversalFile(true, out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-dfs.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildComponentsCycleFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-components-cycle.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildDijkstraFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-dijkstra.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildBellmanFordFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-bellman-ford.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildKahnFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-kahn.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildBipartiteFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/A-bipartite.txt", out)) {
        return 1;
    }
    return allOk ? 0 : 1;
}
