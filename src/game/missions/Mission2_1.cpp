#include "game/missions/Mission2_1.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

Mission2_1::Mission2_1()
    : reference{}, tentative{}, settled{}, settleOrder{}, pathEdges{},
      clickedEdges{}, pathEdge{}, clickedPath{}, settleCount(0), pathCount(0),
      clickedCount(0), phase(0), heatTotal(0), sourceVertex(0),
      targetVertex(0) {
}

bool Mission2_1::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    const StageDef& stage = defIn.stages[0];
    quietTrace.clear();
    quietTrace.setRecord(false);
    PathResult check;
    const int error = Algo::dijkstra(stage.graph, stage.source, check, quietTrace);
    const int model = error == ErrorCode::OK && stage.target >= 0 &&
                      stage.target < stage.graph.vertexCount()
                          ? check.dist[stage.target]
                          : Limits::INF;
    if (model != stage.expectedValue) {
        message = "reference mismatch: model shortest path " +
                  std::to_string(model) + ", level file " +
                  std::to_string(stage.expectedValue);
        return false;
    }
    sourceVertex = stage.source;
    targetVertex = stage.target;
    buildStage(0);
    message = "ok";
    return true;
}

void Mission2_1::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || phase != 0) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (settled[v] || tentative[v] >= Limits::INF ||
        tentative[v] != minimumTentative()) {
        addMistake();
        setMessage("Wrong: settle the cheapest tentative vertex");
        return;
    }
    settleVertex(v);
}

void Mission2_1::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || phase != 1) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (!pathEdge[e] || clickedPath[e]) {
        addMistake();
        setMessage("Wrong: that edge is not on the path");
        return;
    }
    clickPathEdge(e);
}

void Mission2_1::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (phase == 0) {
        const int v = nextGuidedVertex();
        if (v < 0) {
            phase = 1;
            setMessage("Click the shortest path edges from A to E");
            return;
        }
        settleVertex(v);
        return;
    }
    const int e = nextGuidedEdge();
    if (e < 0) {
        finish(heatTotal);
        return;
    }
    clickPathEdge(e);
}

void Mission2_1::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission2_1::buildStage(int stage) {
    (void)stage;
    quietTrace.clear();
    quietTrace.setRecord(false);
    const int source = sourceVertex >= 0 && sourceVertex < graph().vertexCount()
                           ? sourceVertex
                           : -1;
    Algo::dijkstra(graph(), source, reference, quietTrace);

    for (int i = 0; i < Limits::MAX_V; ++i) {
        tentative[i] = Limits::INF;
        settled[i] = false;
        settleOrder[i] = -1;
    }
    for (int i = 0; i < Limits::MAX_E; ++i) {
        pathEdges[i] = -1;
        clickedEdges[i] = -1;
        pathEdge[i] = false;
        clickedPath[i] = false;
    }
    settleCount = 0;
    pathCount = 0;
    clickedCount = 0;
    heatTotal = 0;
    phase = 0;
    tentative[sourceVertex] = 0;
    computePathEdges();
    trace().clear();

    setVertexState(sourceVertex, VisState::CURRENT);
    setMessage("Click the next vertex to settle");
}

void Mission2_1::computePathEdges() {
    // Parents walk target -> source; reverse so Step/Run follow A -> ... -> E.
    int v = targetVertex;
    for (int guard = 0;
         guard < Limits::MAX_V && v >= 0 && v < graph().vertexCount();
         ++guard) {
        const int e = reference.parentEdge[v];
        if (e < 0 || e >= graph().edgeCount() || pathEdge[e]) {
            break;
        }
        pathEdge[e] = true;
        pathEdges[pathCount] = e;
        ++pathCount;
        v = reference.parent[v];
    }
    for (int i = 0; i < pathCount / 2; ++i) {
        const int other = pathCount - 1 - i;
        const int swap = pathEdges[i];
        pathEdges[i] = pathEdges[other];
        pathEdges[other] = swap;
    }
}

bool Mission2_1::allSettled() const {
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (!settled[v] && tentative[v] < Limits::INF) {
            return false;
        }
    }
    return true;
}

int Mission2_1::minimumTentative() const {
    int best = Limits::INF;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (!settled[v] && tentative[v] < best) {
            best = tentative[v];
        }
    }
    return best;
}

int Mission2_1::nextGuidedVertex() const {
    for (int i = 0; i < reference.settleCount; ++i) {
        const int v = reference.settleOrder[i];
        if (v >= 0 && v < graph().vertexCount() && !settled[v]) {
            return v;
        }
    }
    return -1;
}

int Mission2_1::nextGuidedEdge() const {
    for (int i = 0; i < pathCount; ++i) {
        const int e = pathEdges[i];
        if (!clickedPath[e]) {
            return e;
        }
    }
    return -1;
}

void Mission2_1::settleVertex(int v) {
    settled[v] = true;
    settleOrder[settleCount] = v;
    ++settleCount;
    setVertexState(v, VisState::VISITED);

    const int adjCount = graph().adjCount(v);
    for (int k = 0; k < adjCount; ++k) {
        const int e = graph().adjEdge(v, k);
        if (e < 0) {
            continue;
        }
        const int u = graph().other(e, v);
        if (u < 0 || u >= graph().vertexCount() || settled[u]) {
            continue;
        }
        const int candidate = tentative[v] + graph().edge(e).weight;
        if (candidate < tentative[u]) {
            tentative[u] = candidate;
            if (tentative[u] < Limits::INF) {
                setVertexState(u, VisState::FRONTIER);
            }
        }
    }

    setMessage("Settled " + graph().vertex(v).label);
    if (allSettled()) {
        phase = 1;
        setMessage("Click the shortest path edges from A to E");
    }
}

void Mission2_1::clickPathEdge(int e) {
    clickedPath[e] = true;
    clickedEdges[clickedCount] = e;
    ++clickedCount;
    setEdgeState(e, VisState::ACCEPTED);
    addRouteHeat(graph().edge(e).heat);
    heatTotal += graph().edge(e).heat;
    setMessage("Accepted " + edgeName(e));
    if (clickedCount == pathCount) {
        finish(heatTotal);
    }
}

std::string Mission2_1::distanceLine(int v) const {
    std::string line = graph().vertex(v).label + ": ";
    if (tentative[v] >= Limits::INF) {
        line += "INF";
    } else {
        line += std::to_string(tentative[v]);
    }
    if (settled[v]) {
        line += "V";
    }
    return line;
}

std::string Mission2_1::edgeName(int e) const {
    const Edge& edge = graph().edge(e);
    return graph().vertex(edge.from).label + "-" +
           graph().vertex(edge.to).label;
}

void Mission2_1::appendLine(PanelSection& section,
                            const std::string& text) const {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

void Mission2_1::fillPanels(LevelView& out) const {
    out.sectionCount = 4;
    for (int i = 0; i < out.sectionCount; ++i) {
        out.sections[i].lineCount = 0;
        out.sections[i].highlightLine = -1;
    }

    PanelSection& distances = out.sections[0];
    distances.title = "DISTANCES";
    for (int v = 0; v < graph().vertexCount(); ++v) {
        appendLine(distances, distanceLine(v));
    }

    PanelSection& queue = out.sections[1];
    queue.title = "QUEUE";
    if (settleCount == 0) {
        appendLine(queue, "none");
    } else {
        for (int i = 0; i < settleCount; ++i) {
            appendLine(queue, graph().vertex(settleOrder[i]).label);
        }
    }

    PanelSection& path = out.sections[2];
    path.title = "PATH";
    if (clickedCount == 0) {
        appendLine(path, "none");
    } else {
        for (int i = 0; i < clickedCount; ++i) {
            appendLine(path, edgeName(clickedEdges[i]));
        }
    }

    PanelSection& question = out.sections[3];
    question.title = "QUESTION";
    appendLine(question, "Q " + std::to_string(phase + 1) + " of 2");
    appendLine(question, phase == 0 ? out.objective
                                    : std::string("Click the shortest path edges"));
    question.highlightLine = 1;
}

bool Mission2_1::validateResult(std::string& message) {
    if (clickedCount != pathCount || pathCount == 0) {
        message = "path incomplete";
        return false;
    }
    if (heatTotal != reference.dist[targetVertex]) {
        message = "path cost is not the shortest cost";
        return false;
    }
    message = "ok";
    return true;
}

std::string Mission2_1::hintText() const {
    if (phase == 0) {
        const int v = nextGuidedVertex();
        if (v >= 0) {
            return "Click " + graph().vertex(v).label;
        }
        return "Click the shortest path edges";
    }
    const int e = nextGuidedEdge();
    if (e >= 0) {
        return "Click edge " + edgeName(e);
    }
    return "Route complete";
}

std::string Mission2_1::complexityText() const {
    return "O((V + E) log V) binary heap";
}

std::string Mission2_1::explanationText() const {
    return "Dijkstra settles the cheapest tentative vertex and relaxes its edges. Following parents from the target gives the shortest path";
}
