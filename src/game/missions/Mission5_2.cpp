#include "game/missions/Mission5_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

static void appendLine(PanelSection& section, const std::string& text) {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

static int arcEdge(int arc) {
    return arc >> 1;
}

static bool arcForward(int arc) {
    return (arc & 1) == 0;
}

static int arcFrom(const Graph& g, int arc) {
    const int e = arcEdge(arc);
    return arcForward(arc) ? g.edge(e).from : g.edge(e).to;
}

static int arcTo(const Graph& g, int arc) {
    const int e = arcEdge(arc);
    return arcForward(arc) ? g.edge(e).to : g.edge(e).from;
}

static int arcResidual(const Graph& g, const int* flow, int arc) {
    const int e = arcEdge(arc);
    if (arcForward(arc)) {
        return g.edge(e).capacity - flow[e];
    }
    return flow[e];
}

Mission5_2::Mission5_2()
    : reference{}, flow{}, parentArc{}, pathArcs{}, pathLength(0),
      pathSelected{}, cutSelected{}, source(0), sink(0), phase(0),
      currentFlow(0) {
}

bool Mission5_2::init(const LevelDef& defIn, std::string& message) {
    source = defIn.stages[0].source;
    sink = defIn.stages[0].target;
    if (source < 0 || sink < 0) {
        message = "flow level needs source and target";
        return false;
    }
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (reference.error != ErrorCode::OK) {
        message = "Edmonds-Karp failed on level graph";
        return false;
    }
    if (reference.maxFlow != defIn.stages[0].expectedValue) {
        message = "reference mismatch: model flow " +
                  std::to_string(reference.maxFlow) + ", level file " +
                  std::to_string(defIn.stages[0].expectedValue);
        return false;
    }
    message = "ok";
    return true;
}

void Mission5_2::onVertexClick(int v) {
    (void)v;
}

void Mission5_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (phase == 1) {
        if (cutSelected[e]) {
            return;
        }
        if (!isCutEdge(e)) {
            addMistake();
            setMessage("Not a min-cut edge");
            setEdgeState(e, VisState::REJECTED);
            return;
        }
        cutSelected[e] = true;
        setEdgeState(e, VisState::ACCEPTED);
        setMessage("Marked cut edge e" + std::to_string(e));
        int marked = 0;
        for (int i = 0; i < reference.cutCount; ++i) {
            if (cutSelected[reference.cutEdges[i]]) {
                ++marked;
            }
        }
        if (marked >= reference.cutCount) {
            finish(currentFlow);
        }
        return;
    }

    if (pathLength <= 0) {
        return;
    }
    if (!edgeOnPath(e)) {
        addMistake();
        setMessage("Edge not on the next augmenting path");
        return;
    }
    for (int i = 0; i < pathLength; ++i) {
        if (arcEdge(pathArcs[i]) == e) {
            pathSelected[i] = true;
            setEdgeState(e, VisState::ACCEPTED);
        }
    }
    if (pathComplete()) {
        applyAugment();
    } else {
        setMessage("Keep clicking the remaining gold path edges");
    }
}

void Mission5_2::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (c == 0) {
        step();
    }
}

void Mission5_2::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (phase == 1) {
        for (int i = 0; i < reference.cutCount; ++i) {
            cutSelected[reference.cutEdges[i]] = true;
            setEdgeState(reference.cutEdges[i], VisState::ACCEPTED);
        }
        finish(currentFlow);
        return;
    }
    if (pathLength <= 0) {
        rebuildPath();
        if (pathLength <= 0) {
            enterCutPhase();
            return;
        }
    }
    for (int i = 0; i < pathLength; ++i) {
        pathSelected[i] = true;
    }
    applyAugment();
}

void Mission5_2::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission5_2::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
    for (int e = 0; e < out.edgeCount; ++e) {
        out.eshowWeight[e] = false;
        out.eweight[e] = graph().edge(e).capacity > 0
                             ? (graph().edge(e).capacity - flow[e])
                             : 0;
        out.eshowWeight[e] = true;
    }
}

void Mission5_2::buildStage(int stage) {
    (void)stage;
    quietTrace.clear();
    quietTrace.setRecord(false);
    reference = FlowResult{};
    Algo::edmondsKarp(graph(), source, sink, reference, quietTrace);

    for (int e = 0; e < Limits::MAX_E; ++e) {
        flow[e] = 0;
        cutSelected[e] = false;
        if (e < graph().edgeCount()) {
            setEdgeState(e, VisState::NORMAL);
        }
    }
    for (int v = 0; v < graph().vertexCount(); ++v) {
        setVertexState(v, VisState::NORMAL);
        parentArc[v] = -1;
    }
    if (source >= 0 && source < graph().vertexCount()) {
        setVertexState(source, VisState::CURRENT);
    }
    if (sink >= 0 && sink < graph().vertexCount()) {
        setVertexState(sink, VisState::VISITED);
    }
    currentFlow = 0;
    phase = 0;
    clearPathSelection();
    rebuildPath();
    setMessage("Click every edge on the next residual path");
    trace().clear();
}

void Mission5_2::rebuildPath() {
    clearPathSelection();
    // Clear old ACCEPT/FRONTIER paint so only the next path is highlighted.
    for (int e = 0; e < graph().edgeCount(); ++e) {
        setEdgeState(e, VisState::NORMAL);
    }
    pathLength = 0;
    for (int v = 0; v < Limits::MAX_V; ++v) {
        parentArc[v] = -1;
    }
    bool visited[Limits::MAX_V] = {};
    int q[Limits::MAX_V];
    int head = 0;
    int tail = 0;
    visited[source] = true;
    q[tail++] = source;
    bool found = false;
    while (head < tail && !found) {
        const int v = q[head++];
        for (int e = 0; e < graph().edgeCount(); ++e) {
            for (int dir = 0; dir < 2; ++dir) {
                const int arc = 2 * e + dir;
                if (arcFrom(graph(), arc) != v) {
                    continue;
                }
                if (arcResidual(graph(), flow, arc) <= 0) {
                    continue;
                }
                const int u = arcTo(graph(), arc);
                if (visited[u]) {
                    continue;
                }
                visited[u] = true;
                parentArc[u] = arc;
                if (u == sink) {
                    found = true;
                    break;
                }
                q[tail++] = u;
            }
            if (found) {
                break;
            }
        }
    }
    if (!found) {
        return;
    }
    int length = 0;
    int v = sink;
    int stack[Limits::MAX_E * 2];
    while (v != source) {
        const int arc = parentArc[v];
        stack[length++] = arc;
        v = arcFrom(graph(), arc);
    }
    pathLength = length;
    for (int i = 0; i < length; ++i) {
        pathArcs[i] = stack[length - 1 - i];
        pathSelected[i] = false;
        // CURRENT (gold) = still need to click; clearer than frontier blue.
        setEdgeState(arcEdge(pathArcs[i]), VisState::CURRENT);
    }
    setMessage("Click every gold edge on the residual path");
}

bool Mission5_2::edgeOnPath(int e) const {
    for (int i = 0; i < pathLength; ++i) {
        if (arcEdge(pathArcs[i]) == e) {
            return true;
        }
    }
    return false;
}

void Mission5_2::clearPathSelection() {
    pathLength = 0;
    for (int i = 0; i < Limits::MAX_E * 2; ++i) {
        pathSelected[i] = false;
        pathArcs[i] = -1;
    }
}

bool Mission5_2::pathComplete() const {
    if (pathLength <= 0) {
        return false;
    }
    for (int i = 0; i < pathLength; ++i) {
        if (!pathSelected[i]) {
            return false;
        }
    }
    return true;
}

void Mission5_2::applyAugment() {
    int bottleneck = 0;
    for (int i = 0; i < pathLength; ++i) {
        const int r = arcResidual(graph(), flow, pathArcs[i]);
        if (i == 0 || r < bottleneck) {
            bottleneck = r;
        }
    }
    for (int i = 0; i < pathLength; ++i) {
        const int arc = pathArcs[i];
        const int e = arcEdge(arc);
        if (arcForward(arc)) {
            flow[e] += bottleneck;
        } else {
            flow[e] -= bottleneck;
        }
        setEdgeState(e, VisState::ACCEPTED);
    }
    currentFlow += bottleneck;
    setMessage("Augmented by " + std::to_string(bottleneck) +
               ", flow " + std::to_string(currentFlow));
    rebuildPath();
    if (pathLength <= 0) {
        enterCutPhase();
    }
}

void Mission5_2::enterCutPhase() {
    phase = 1;
    for (int e = 0; e < graph().edgeCount(); ++e) {
        setEdgeState(e, VisState::NORMAL);
    }
    for (int i = 0; i < reference.cutCount; ++i) {
        setEdgeState(reference.cutEdges[i], VisState::CURRENT);
    }
    setMessage("Click every gold min-cut edge");
}

bool Mission5_2::isCutEdge(int e) const {
    for (int i = 0; i < reference.cutCount; ++i) {
        if (reference.cutEdges[i] == e) {
            return true;
        }
    }
    return false;
}

void Mission5_2::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    out.choiceCount = 1;
    out.choices[0].text = "Step path";
    out.choices[0].enabled = true;
}

void Mission5_2::fillPanels(LevelView& out) const {
    out.sectionCount = 3;

    PanelSection& flowPanel = out.sections[0];
    flowPanel.title = "FLOW";
    flowPanel.lineCount = 0;
    flowPanel.highlightLine = -1;
    appendLine(flowPanel, "value " + std::to_string(currentFlow) + " / " +
                              std::to_string(reference.maxFlow));
    for (int e = 0; e < graph().edgeCount(); ++e) {
        const Edge& ed = graph().edge(e);
        appendLine(flowPanel,
                   graph().vertex(ed.from).label + ">" +
                       graph().vertex(ed.to).label + " " +
                       std::to_string(flow[e]) + "/" +
                       std::to_string(ed.capacity));
    }

    PanelSection& path = out.sections[1];
    path.title = phase == 0 ? "PATH" : "CUT";
    path.lineCount = 0;
    path.highlightLine = -1;
    if (phase == 0) {
        for (int i = 0; i < pathLength; ++i) {
            const int e = arcEdge(pathArcs[i]);
            std::string line = "e" + std::to_string(e);
            if (!arcForward(pathArcs[i])) {
                line += " rev";
            }
            if (pathSelected[i]) {
                line += " ok";
            }
            appendLine(path, line);
        }
    } else {
        for (int i = 0; i < reference.cutCount; ++i) {
            const int e = reference.cutEdges[i];
            std::string line = "e" + std::to_string(e);
            if (cutSelected[e]) {
                line += " ok";
            }
            appendLine(path, line);
        }
    }

    PanelSection& help = out.sections[2];
    help.title = "HELP";
    help.lineCount = 0;
    help.highlightLine = -1;
    if (phase == 0) {
        appendLine(help, "Residual labels are on edges");
        appendLine(help, "Step path auto-augments");
    } else {
        appendLine(help, "Click every cut edge");
        appendLine(help, "Flow must equal cut capacity");
    }
}

bool Mission5_2::validateResult(std::string& message) {
    FlowResult player = reference;
    for (int e = 0; e < graph().edgeCount(); ++e) {
        player.flow[e] = flow[e];
    }
    player.maxFlow = currentFlow;
    player.cutCount = 0;
    for (int i = 0; i < reference.cutCount; ++i) {
        const int e = reference.cutEdges[i];
        if (!cutSelected[e]) {
            message = "missing cut edge";
            return false;
        }
        player.cutEdges[player.cutCount] = e;
        ++player.cutCount;
    }
    if (!Validator::checkFlow(graph(), source, sink, player, message)) {
        return false;
    }
    message = "ok";
    return true;
}

std::string Mission5_2::explanationText() const {
    return "Edmonds-Karp augments shortest residual paths until max flow";
}
