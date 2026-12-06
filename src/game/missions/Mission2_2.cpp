#include "game/missions/Mission2_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

Mission2_2::Mission2_2()
    : reference{}, stageSources{}, dist{}, parent{}, parentEdge{}, witness{},
      pathEdges{}, pathMask{}, clickedPath{}, sourceVertex(0),
      targetVertex(0), pass(1), passLimit(0), lastRelaxed(-1),
      expectedPathCount(0), expectedHeat(0), pathCount(0), pathHeat(0),
      witnessCount(0), choice(-1), clickedVertex(-1), phase(0),
      carriedMistakes(0), carriedPathHeat(0) {
}

bool Mission2_2::init(const LevelDef& defIn, std::string& message) {
    for (int i = 0; i < defIn.stageCount && i < LevelLimits::MAX_STAGES; ++i) {
        stageSources[i] = defIn.stages[i].source;
    }
    sourceVertex = defIn.stages[0].source;
    targetVertex = defIn.stages[0].target;
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (!checkReferences(defIn, message)) {
        return false;
    }
    message = "ok";
    return true;
}

void Mission2_2::computeWitness(const Graph& g, const PathResult& result,
                                int* out, int& count) const {
    count = 0;
    const int vertices = g.vertexCount();
    int v = result.cycleVertex;
    if (v < 0 || v >= vertices) {
        return;
    }
    for (int i = 0; i < vertices; ++i) {
        const int p = result.parent[v];
        if (p < 0 || p >= vertices) {
            break;
        }
        v = p;
    }
    bool seen[Limits::MAX_V] = {};
    for (int guard = 0; guard < Limits::MAX_V && v >= 0 &&
                        v < vertices && !seen[v]; ++guard) {
        seen[v] = true;
        out[count] = v;
        ++count;
        v = result.parent[v];
    }
    for (int i = 1; i < count; ++i) {
        const int key = out[i];
        int j = i - 1;
        while (j >= 0 && out[j] > key) {
            out[j + 1] = out[j];
            --j;
        }
        out[j + 1] = key;
    }
}

bool Mission2_2::checkReferences(const LevelDef& defIn,
                                 std::string& message) const {
    quietTrace.clear();
    quietTrace.setRecord(false);
    const StageDef& first = defIn.stages[0];
    PathResult model;
    if (Algo::bellmanFord(first.graph, first.source, model, quietTrace) !=
            ErrorCode::OK || model.hasNegativeCycle) {
        message = "stage 1: bellman ford failed";
        return false;
    }
    int vertices[Limits::MAX_V];
    const int vertexCount = Algo::pathTo(model, first.target, vertices);
    if (vertexCount < 2) {
        message = "reference mismatch: no reference path";
        return false;
    }
    int edges[Limits::MAX_E];
    int edgeCount = 0;
    for (int i = 0; i + 1 < vertexCount; ++i) {
        const int to = vertices[i + 1];
        const int edge = model.parentEdge[to];
        if (edge < 0 || edge >= first.graph.edgeCount() ||
            model.parent[to] != vertices[i]) {
            message = "reference mismatch: bad reference path";
            return false;
        }
        edges[edgeCount] = edge;
        ++edgeCount;
    }
    int heat = 0;
    for (int i = 0; i < edgeCount; ++i) {
        heat += first.graph.edge(edges[i]).heat;
    }
    if (heat != first.expectedValue || edgeCount != first.expectedListCount) {
        message = "reference mismatch: model route heat " +
                  std::to_string(heat) + ", level file " +
                  std::to_string(first.expectedValue);
        return false;
    }
    for (int i = 0; i < edgeCount; ++i) {
        if (edges[i] != first.expectedList[i]) {
            message = "reference mismatch: route edge list";
            return false;
        }
    }

    const StageDef& second = defIn.stages[1];
    PathResult cycleModel;
    if (Algo::bellmanFord(second.graph, second.source, cycleModel, quietTrace) !=
            ErrorCode::OK || !cycleModel.hasNegativeCycle) {
        message = "stage 2: no reachable negative cycle";
        return false;
    }
    int found[Limits::MAX_V];
    int foundCount = 0;
    computeWitness(second.graph, cycleModel, found, foundCount);
    if (foundCount != second.expectedValue ||
        foundCount != second.expectedListCount) {
        message = "reference mismatch: model witness " +
                  std::to_string(foundCount) + ", level file " +
                  std::to_string(second.expectedValue);
        return false;
    }
    for (int i = 0; i < foundCount; ++i) {
        if (found[i] != second.expectedList[i]) {
            message = "reference mismatch: witness list";
            return false;
        }
    }
    return true;
}

bool Mission2_2::inWitness(int v) const {
    for (int i = 0; i < witnessCount; ++i) {
        if (witness[i] == v) {
            return true;
        }
    }
    return false;
}

bool Mission2_2::relaxable(int e, int& from, int& to,
                           int& candidate) const {
    if (e < 0 || e >= graph().edgeCount()) {
        return false;
    }
    const Edge& edge = graph().edge(e);
    if (edge.directed) {
        if (dist[edge.from] >= Limits::INF) {
            return false;
        }
        const long long value = static_cast<long long>(dist[edge.from]) +
                                edge.weight;
        if (value >= Limits::INF || value >= dist[edge.to]) {
            return false;
        }
        from = edge.from;
        to = edge.to;
        candidate = static_cast<int>(value);
        return true;
    }
    for (int direction = 0; direction < 2; ++direction) {
        const int a = direction == 0 ? edge.from : edge.to;
        const int b = direction == 0 ? edge.to : edge.from;
        if (dist[a] >= Limits::INF) {
            continue;
        }
        const long long value = static_cast<long long>(dist[a]) + edge.weight;
        if (value < Limits::INF && value < dist[b]) {
            from = a;
            to = b;
            candidate = static_cast<int>(value);
            return true;
        }
    }
    return false;
}

void Mission2_2::relaxEdge(int e) {
    int from = -1;
    int to = -1;
    int candidate = 0;
    if (!relaxable(e, from, to, candidate)) {
        return;
    }
    dist[to] = candidate;
    parent[to] = from;
    parentEdge[to] = e;
    setEdgeState(e, VisState::CURRENT);
    lastRelaxed = e;
    setMessage("Relaxed " + edgeName(e));
    bool more = false;
    for (int i = 0; i < graph().edgeCount() && !more; ++i) {
        int a = -1;
        int b = -1;
        int value = 0;
        more = relaxable(i, a, b, value);
    }
    if (!more) {
        advancePass();
    }
}

void Mission2_2::clearCurrentEdges() {
    for (int i = 0; i < graph().edgeCount(); ++i) {
        if (edgeState(i) == VisState::CURRENT) {
            setEdgeState(i, VisState::NORMAL);
        }
    }
    lastRelaxed = -1;
}

void Mission2_2::advancePass() {
    clearCurrentEdges();
    ++pass;
    if (pass > passLimit) {
        pass = passLimit;
        phase = 1;
        setMessage("Click the path edges");
        return;
    }
    setMessage("Pass " + std::to_string(pass));
}

void Mission2_2::acceptPathEdge(int e) {
    clickedPath[e] = true;
    pathEdges[pathCount] = e;
    ++pathCount;
    setEdgeState(e, VisState::ACCEPTED);
    const int heat = graph().edge(e).heat;
    addRouteHeat(heat);
    pathHeat += heat;
    setMessage("Accepted " + edgeName(e));
    if (pathCount == expectedPathCount) {
        advanceStage();
    }
}

void Mission2_2::finishStage1() {
    finish(score().heat());
}

void Mission2_2::finishStage2() {
    finish(score().heat());
}

void Mission2_2::markWrong(const char* text) {
    addMistake();
    setMessage(text);
}

void Mission2_2::buildStage(int stage) {
    restoreMistakes(carriedMistakes);
    addRouteHeat(carriedPathHeat);
    trace().clear();
    quietTrace.clear();
    quietTrace.setRecord(false);
    const int source = stageSources[stage];
    Algo::bellmanFord(graph(), source, reference, quietTrace);

    for (int i = 0; i < Limits::MAX_V; ++i) {
        dist[i] = Limits::INF;
        parent[i] = -1;
        parentEdge[i] = -1;
        witness[i] = -1;
    }
    for (int i = 0; i < Limits::MAX_E; ++i) {
        pathEdges[i] = -1;
        pathMask[i] = false;
        clickedPath[i] = false;
    }
    dist[source] = 0;
    pass = 1;
    passLimit = graph().vertexCount() - 1;
    lastRelaxed = -1;
    pathCount = 0;
    pathHeat = 0;
    choice = -1;
    clickedVertex = -1;
    phase = 0;
    witnessCount = 0;

    if (stage == 0) {
        int vertices[Limits::MAX_V];
        const int count = Algo::pathTo(reference, targetVertex, vertices);
        expectedPathCount = 0;
        expectedHeat = 0;
        for (int i = 0; i + 1 < count && i + 1 < Limits::MAX_V; ++i) {
            const int to = vertices[i + 1];
            const int e = reference.parentEdge[to];
            if (e < 0 || e >= graph().edgeCount()) {
                continue;
            }
            pathMask[e] = true;
            if (expectedPathCount < Limits::MAX_E) {
                pathEdges[expectedPathCount] = e;
            }
            ++expectedPathCount;
            expectedHeat += graph().edge(e).heat;
        }
        setVertexState(source, VisState::CURRENT);
        setMessage("Click an edge that relaxes");
    } else {
        computeWitness(graph(), reference, witness, witnessCount);
        setMessage("Is a negative cycle reachable");
    }
}

void Mission2_2::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 || phase != 1) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (!inWitness(v)) {
        markWrong("Wrong: that vertex is not on the cycle");
        return;
    }
    clickedVertex = v;
    setVertexState(v, VisState::ACCEPTED);
    setMessage("Correct");
    finishStage2();
}

void Mission2_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 0) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (phase == 0) {
        int from = -1;
        int to = -1;
        int candidate = 0;
        if (!relaxable(e, from, to, candidate)) {
            markWrong("Wrong: that edge does not relax now");
            return;
        }
        relaxEdge(e);
        return;
    }
    if (!pathMask[e] || clickedPath[e]) {
        markWrong("Wrong: that edge is not on the path");
        return;
    }
    acceptPathEdge(e);
}

void Mission2_2::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 0) {
        if (phase != 0 || c != 0) {
            return;
        }
        int from = -1;
        int to = -1;
        int candidate = 0;
        bool pending = false;
        for (int i = 0; i < graph().edgeCount() && !pending; ++i) {
            pending = relaxable(i, from, to, candidate);
        }
        if (pending) {
            markWrong("Wrong: relaxable edges remain");
            return;
        }
        advancePass();
        return;
    }
    if (phase != 0 || (c != 0 && c != 1)) {
        return;
    }
    if (c != 0) {
        markWrong("Wrong: the cycle is reachable");
        return;
    }
    choice = 0;
    phase = 1;
    setMessage("Click a vertex on the cycle");
}

void Mission2_2::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 0) {
        if (phase == 0) {
            for (int i = 0; i < graph().edgeCount(); ++i) {
                int from = -1;
                int to = -1;
                int candidate = 0;
                if (relaxable(i, from, to, candidate)) {
                    relaxEdge(i);
                    return;
                }
            }
            advancePass();
            return;
        }
        for (int i = 0; i < expectedPathCount && i < Limits::MAX_E; ++i) {
            const int e = pathEdges[i];
            if (e < 0 || e >= graph().edgeCount()) {
                continue;
            }
            if (!clickedPath[e]) {
                acceptPathEdge(e);
                return;
            }
        }
        advanceStage();
        return;
    }
    if (phase == 0) {
        choice = 0;
        phase = 1;
        setMessage("Click a vertex on the cycle");
        return;
    }
    if (witnessCount > 0) {
        onVertexClick(witness[0]);
    } else {
        finishStage2();
    }
}

void Mission2_2::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission2_2::restart() {
    carriedMistakes = 0;
    carriedPathHeat = 0;
    MissionBase::restart();
}

void Mission2_2::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission2_2::advanceStage() {
    if (stageIndex() + 1 >= stageCount()) {
        finish(score().heat());
        return;
    }
    carriedMistakes = currentMistakes();
    carriedPathHeat = pathHeat;
    nextStage();
}

std::string Mission2_2::distanceLine(int v) const {
    std::string line = graph().vertex(v).label + ": ";
    if (dist[v] >= Limits::INF) {
        line += "INF";
    } else {
        if (v == sourceVertex || parent[v] < 0) {
            line += "> ";
        } else {
            line += "V ";
        }
        line += std::to_string(dist[v]);
    }
    return line;
}

std::string Mission2_2::edgeName(int e) const {
    const Edge& edge = graph().edge(e);
    return graph().vertex(edge.from).label + "-" +
           graph().vertex(edge.to).label;
}

void Mission2_2::appendLine(PanelSection& section,
                            const std::string& text) const {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

void Mission2_2::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 0) {
        if (phase != 0) {
            return;
        }
        out.choiceCount = 1;
        out.choices[0].text = "Next pass";
        out.choices[0].enabled = true;
        return;
    }
    if (phase != 0) {
        return;
    }
    out.choiceCount = 2;
    out.choices[0].text = "Reachable";
    out.choices[0].enabled = true;
    out.choices[1].text = "Not reachable";
    out.choices[1].enabled = true;
}

void Mission2_2::fillPanels(LevelView& out) const {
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

    PanelSection& passes = out.sections[1];
    passes.title = "PASS";
    if (stageIndex() == 0) {
        appendLine(passes, "Pass " + std::to_string(pass) + " of " +
                               std::to_string(passLimit));
        if (lastRelaxed >= 0) {
            appendLine(passes, "Last " + edgeName(lastRelaxed));
        } else {
            appendLine(passes, "Last none");
        }
    } else {
        appendLine(passes, "Cycle check " + std::to_string(witnessCount));
    }

    PanelSection& path = out.sections[2];
    path.title = "PATH";
    if (pathCount == 0) {
        appendLine(path, "none");
    } else {
        for (int i = 0; i < pathCount; ++i) {
            appendLine(path, edgeName(pathEdges[i]));
        }
    }

    PanelSection& question = out.sections[3];
    question.title = "QUESTION";
    appendLine(question, "Q " + std::to_string(stageIndex() + 1) + " of 2");
    appendLine(question, out.objective);
    question.highlightLine = 1;
}

PathResult Mission2_2::playerResult(int cycleVertex) const {
    PathResult result;
    result.error = ErrorCode::OK;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        result.dist[i] = dist[i];
        result.parent[i] = parent[i];
        result.parentEdge[i] = parentEdge[i];
        result.settleOrder[i] = -1;
    }
    result.settleCount = 0;
    result.hasNegativeCycle = cycleVertex >= 0;
    result.cycleVertex = cycleVertex;
    return result;
}

bool Mission2_2::validateResult(std::string& message) {
    if (stageIndex() == 0) {
        if (pathCount != expectedPathCount || pathHeat != expectedHeat) {
            message = "route heat does not match the reference";
            return false;
        }
        const PathResult player = playerResult(-1);
        if (!Validator::checkShortestPath(graph(), sourceVertex, player,
                                          message)) {
            return false;
        }
        message = "ok";
        return true;
    }
    if (choice != 0 || !inWitness(clickedVertex)) {
        message = "cycle answer is not the model witness";
        return false;
    }
    const PathResult player = playerResult(clickedVertex);
    if (!Validator::checkShortestPath(graph(), sourceVertex, player,
                                      message)) {
        return false;
    }
    if (!inWitness(clickedVertex)) {
        message = "cycle vertex";
        return false;
    }
    message = "ok";
    return true;
}

std::string Mission2_2::hintText() const {
    if (stageIndex() == 0) {
        if (phase == 0) {
            for (int e = 0; e < graph().edgeCount(); ++e) {
                int from = -1;
                int to = -1;
                int candidate = 0;
                if (relaxable(e, from, to, candidate)) {
                    return "Click edge " + edgeName(e);
                }
            }
            return "Choose Next pass";
        }
        for (int i = 0; i < expectedPathCount && i < Limits::MAX_E; ++i) {
            const int e = pathEdges[i];
            if (e >= 0 && e < graph().edgeCount() && !clickedPath[e]) {
                return "Click path edge " + edgeName(e);
            }
        }
        return "Route complete";
    }
    if (phase == 0) {
        return "Choose Reachable";
    }
    if (witnessCount > 0) {
        return "Click " + graph().vertex(witness[0]).label;
    }
    return "Cycle identified";
}

std::string Mission2_2::complexityText() const {
    return "O(VE) adjacency lists";
}

std::string Mission2_2::explanationText() const {
    return "Bellman Ford relaxes every edge V minus 1 times. A later relaxation means a negative cycle is reachable";
}
