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

    static std::string bools(const bool* values, int count) {
        std::string out;
        for (int i = 0; i < count; ++i) {
            if (i > 0) {
                out += ',';
            }
            out += values[i] ? "true" : "false";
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
               " capacity=" + EvText::num(e.capacity) +
               " directed=" + EvText::boolean(e.directed) + "\n";
    }
}

static void addStep(std::string& out, int index, const Step& step) {
    out += "step " + EvText::num(index) + " kind=" + EvText::kindName(step.kind) +
           " a=" + EvText::num(step.a) + " b=" + EvText::num(step.b) +
           " c=" + EvText::num(step.c) + " d=" + EvText::num(step.d) + "\n";
}

static void addTrace(std::string& out, const Trace& trace) {
    out += "steps=" + EvText::num(trace.size()) + "\n";
    for (int i = 0; i < trace.size(); ++i) {
        addStep(out, i, trace.at(i));
    }
}

static void addFlowTrace(std::string& out, const Graph& g, const Trace& trace) {
    out += "steps=" + EvText::num(trace.size()) + "\n";
    int flow[Limits::MAX_E] = {};
    int augmentCount = 0;
    for (int i = 0; i < trace.size(); ++i) {
        const Step& step = trace.at(i);
        addStep(out, i, step);
        if (step.kind == StepKind::FLOW_UPDATE && step.a >= 0 &&
            step.a < g.edgeCount()) {
            flow[step.a] = step.b;
        }
        if (step.kind == StepKind::AUGMENT) {
            ++augmentCount;
            out += "residual after augment " + EvText::num(augmentCount) + "\n";
            for (int e = 0; e < g.edgeCount(); ++e) {
                const int forward = g.edge(e).capacity - flow[e];
                out += "residual e" + EvText::num(e) + " forward=" +
                       EvText::num(forward) + " reverse=" + EvText::num(flow[e]) +
                       "\n";
            }
        }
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

static void buildK1(Graph& g) {
    g.init();
    for (int i = 0; i < 5; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 80,
                         120 + (i % 2) * 70);
    }
    g.addEdge(0, 1, 4, 0, false, 0);
    g.addEdge(0, 2, 1, 0, false, 0);
    g.addEdge(1, 2, 2, 0, false, 0);
    g.addEdge(1, 3, 5, 0, false, 0);
    g.addEdge(2, 3, 8, 0, false, 0);
    g.addEdge(3, 4, 3, 0, false, 0);
}

static void buildBridgeGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 5; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 80,
                         120 + (i % 2) * 70);
    }
    g.addEdge(0, 1, 1, 0, false, 0);
    g.addEdge(1, 2, 1, 0, false, 0);
    g.addEdge(2, 0, 1, 0, false, 0);
    g.addEdge(2, 3, 1, 0, false, 0);
    g.addEdge(3, 4, 1, 0, false, 0);
}

static void buildFlowGraph(Graph& g) {
    g.init();
    for (int i = 0; i < 4; ++i) {
        addLabeledVertex(g, static_cast<char>('A' + i), 80 + i * 90,
                         120 + (i % 2) * 70);
    }
    g.addEdge(0, 1, 0, 3, true, 0);
    g.addEdge(0, 2, 0, 2, true, 0);
    g.addEdge(1, 2, 0, 1, true, 0);
    g.addEdge(1, 3, 0, 2, true, 0);
    g.addEdge(2, 3, 0, 3, true, 0);
}

static bool buildKruskalFile(std::string& out) {
    Graph g;
    buildK1(g);
    MstResult res;
    Trace* trace = new Trace();
    const int err = Algo::kruskal(g, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "run=kruskal\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "edges=" + EvText::ints(res.edges, res.edgeCount) + "\n";
    out += "edgeCount=" + EvText::num(res.edgeCount) + "\n";
    out += "totalWeight=" + EvText::num(res.totalWeight) + "\n";
    out += "connected=" + std::string(EvText::boolean(res.connected)) + "\n";
    out += "components=" + EvText::num(res.components) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkMst(g, res, message);
    addVerdict(out, "checkMst", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildPrimFile(std::string& out) {
    Graph g;
    buildK1(g);
    MstResult res;
    Trace* trace = new Trace();
    const int err = Algo::prim(g, 0, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "run=prim\n";
    out += "start=0\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "edges=" + EvText::ints(res.edges, res.edgeCount) + "\n";
    out += "edgeCount=" + EvText::num(res.edgeCount) + "\n";
    out += "totalWeight=" + EvText::num(res.totalWeight) + "\n";
    out += "connected=" + std::string(EvText::boolean(res.connected)) + "\n";
    out += "components=" + EvText::num(res.components) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkMst(g, res, message);
    addVerdict(out, "checkMst", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildBridgesFile(std::string& out) {
    Graph g;
    buildBridgeGraph(g);
    BridgeResult res;
    Trace* trace = new Trace();
    const int err = Algo::bridges(g, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "run=bridges\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addTrace(out, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "bridges=" + EvText::ints(res.bridges, res.bridgeCount) + "\n";
    out += "bridgeCount=" + EvText::num(res.bridgeCount) + "\n";
    out += "articulation=" +
           EvText::ints(res.articulation, res.articulationCount) + "\n";
    out += "articulationCount=" + EvText::num(res.articulationCount) + "\n";
    out += "disc=" + EvText::ints(res.disc, g.vertexCount()) + "\n";
    out += "low=" + EvText::ints(res.low, g.vertexCount()) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkBridges(g, res, message);
    addVerdict(out, "checkBridges", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

static bool buildFlowFile(std::string& out) {
    Graph g;
    buildFlowGraph(g);
    FlowResult res;
    Trace* trace = new Trace();
    const int err = Algo::edmondsKarp(g, 0, 3, res, *trace);
    out += "1 INITIAL GRAPH AND PARAMETERS\n";
    addGraph(out, g);
    out += "run=edmondsKarp\n";
    out += "source=0\n";
    out += "sink=3\n";
    out += "\n2 INTERMEDIATE STATES\n";
    addFlowTrace(out, g, *trace);
    out += "\n3 FINAL OUTPUT\n";
    out += "error=" + EvText::num(err) + "\n";
    out += "maxFlow=" + EvText::num(res.maxFlow) + "\n";
    out += "flow=" + EvText::ints(res.flow, g.edgeCount()) + "\n";
    out += "cutEdges=" + EvText::ints(res.cutEdges, res.cutCount) + "\n";
    out += "cutCount=" + EvText::num(res.cutCount) + "\n";
    out += "reachable=" + EvText::bools(res.reachable, g.vertexCount()) + "\n";
    out += "\n4 CORRECTNESS VERIFICATION\n";
    std::string message;
    const bool ok = Validator::checkFlow(g, 0, 3, res, message);
    addVerdict(out, "checkFlow", ok, message);
    delete trace;
    return err == ErrorCode::OK && ok;
}

int main() {
    bool allOk = true;
    std::string out;
    out.clear();
    if (!buildKruskalFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/B-kruskal.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildPrimFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/B-prim.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildBridgesFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/B-bridges.txt", out)) {
        return 1;
    }
    out.clear();
    if (!buildFlowFile(out)) {
        allOk = false;
    }
    if (!writeFile("docs/evidence/B-edmonds-karp.txt", out)) {
        return 1;
    }
    return allOk ? 0 : 1;
}
