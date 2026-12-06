#include "game/missions/Mission3_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "util/UnionFind.h"
#include "validate/Validator.h"

#include <string>

static void appendLine(PanelSection& section, const std::string& text) {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

Mission3_2::Mission3_2()
    : reference{}, inTree{}, playerAccepted{}, acceptedWeight(0), startVertex(0),
      treeCount(0) {
}

bool Mission3_2::init(const LevelDef& defIn, std::string& message) {
    startVertex = defIn.stages[0].start;
    if (startVertex < 0) {
        startVertex = 0;
    }
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (reference.error != ErrorCode::OK) {
        message = "Prim failed on level graph";
        return false;
    }
    if (reference.totalWeight != defIn.stages[0].expectedValue) {
        message = "reference mismatch: model MST " +
                  std::to_string(reference.totalWeight) + ", level file " +
                  std::to_string(defIn.stages[0].expectedValue);
        return false;
    }
    message = "ok";
    return true;
}

void Mission3_2::onVertexClick(int v) {
    (void)v;
}

void Mission3_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (!isCrossing(e)) {
        addMistake();
        setMessage("Not a crossing edge");
        return;
    }
    const int best = cheapestWeight();
    if (graph().edge(e).weight != best) {
        addMistake();
        setMessage("Cheaper crossing edge exists");
        return;
    }
    acceptEdge(e);
}

void Mission3_2::onChoice(int c) {
    (void)c;
}

void Mission3_2::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    refreshCandidates();
    int bestEdge = -1;
    int bestWeight = 0;
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (!isCrossing(e)) {
            continue;
        }
        const int w = graph().edge(e).weight;
        if (bestEdge < 0 || w < bestWeight ||
            (w == bestWeight && e < bestEdge)) {
            bestEdge = e;
            bestWeight = w;
        }
    }
    if (bestEdge < 0) {
        finish(acceptedWeight);
        return;
    }
    acceptEdge(bestEdge);
}

void Mission3_2::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission3_2::view(LevelView& out) const {
    MissionBase::view(out);
}

void Mission3_2::buildStage(int stage) {
    (void)stage;
    if (startVertex < 0 || startVertex >= graph().vertexCount()) {
        startVertex = 0;
    }
    quietTrace.clear();
    quietTrace.setRecord(false);
    reference = MstResult{};
    Algo::prim(graph(), startVertex, reference, quietTrace);

    for (int v = 0; v < Limits::MAX_V; ++v) {
        inTree[v] = false;
    }
    for (int e = 0; e < Limits::MAX_E; ++e) {
        playerAccepted[e] = false;
        if (e < graph().edgeCount()) {
            setEdgeState(e, VisState::NORMAL);
        }
    }
    acceptedWeight = 0;
    treeCount = 0;
    if (graph().vertexCount() > 0) {
        inTree[startVertex] = true;
        treeCount = 1;
    }
    paintTree();
    refreshCandidates();
    setMessage("Click the cheapest edge leaving the tree");
    trace().clear();
}

void Mission3_2::refreshCandidates() {
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (playerAccepted[e]) {
            setEdgeState(e, VisState::ACCEPTED);
        } else if (isCrossing(e)) {
            setEdgeState(e, VisState::FRONTIER);
        } else {
            setEdgeState(e, VisState::NORMAL);
        }
    }
}

bool Mission3_2::isCrossing(int edgeId) const {
    const Edge& e = graph().edge(edgeId);
    const bool a = inTree[e.from];
    const bool b = inTree[e.to];
    return a != b;
}

int Mission3_2::cheapestWeight() const {
    int best = -1;
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (!isCrossing(e)) {
            continue;
        }
        const int w = graph().edge(e).weight;
        if (best < 0 || w < best) {
            best = w;
        }
    }
    return best;
}

void Mission3_2::acceptEdge(int edgeId) {
    const Edge& e = graph().edge(edgeId);
    playerAccepted[edgeId] = true;
    acceptedWeight += e.weight;
    if (!inTree[e.from]) {
        inTree[e.from] = true;
        ++treeCount;
    }
    if (!inTree[e.to]) {
        inTree[e.to] = true;
        ++treeCount;
    }
    setEdgeState(edgeId, VisState::ACCEPTED);
    paintTree();
    refreshCandidates();
    setMessage("Grew tree with e" + std::to_string(edgeId));
    bool anyCrossing = false;
    for (int e2 = 0; e2 < graph().edgeCount(); ++e2) {
        if (isCrossing(e2)) {
            anyCrossing = true;
            break;
        }
    }
    if (!anyCrossing) {
        finish(acceptedWeight);
    }
}

void Mission3_2::paintTree() {
    for (int v = 0; v < graph().vertexCount(); ++v) {
        setVertexState(v, inTree[v] ? VisState::VISITED : VisState::NORMAL);
    }
    if (startVertex >= 0 && startVertex < graph().vertexCount()) {
        setVertexState(startVertex, VisState::CURRENT);
    }
}

std::string Mission3_2::edgeLabel(int edgeId) const {
    const Edge& e = graph().edge(edgeId);
    return "e" + std::to_string(edgeId) + " " + graph().vertex(e.from).label +
           "-" + graph().vertex(e.to).label + " w" +
           std::to_string(e.weight);
}

void Mission3_2::fillPanels(LevelView& out) const {
    out.sectionCount = 3;

    PanelSection& tree = out.sections[0];
    tree.title = "TREE";
    tree.lineCount = 0;
    tree.highlightLine = -1;
    appendLine(tree, "start " + graph().vertex(startVertex).label);
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (inTree[v]) {
            appendLine(tree, graph().vertex(v).label);
        }
    }

    PanelSection& cross = out.sections[1];
    cross.title = "CROSSING";
    cross.lineCount = 0;
    cross.highlightLine = -1;
    const int best = cheapestWeight();
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (!isCrossing(e)) {
            continue;
        }
        std::string line = edgeLabel(e);
        if (graph().edge(e).weight == best) {
            line += " best";
            if (cross.highlightLine < 0) {
                cross.highlightLine = cross.lineCount;
            }
        }
        appendLine(cross, line);
    }

    PanelSection& chosen = out.sections[2];
    chosen.title = "CHOSEN";
    chosen.lineCount = 0;
    chosen.highlightLine = -1;
    appendLine(chosen, "weight " + std::to_string(acceptedWeight));
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (playerAccepted[e]) {
            appendLine(chosen, edgeLabel(e));
        }
    }
}

bool Mission3_2::validateResult(std::string& message) {
    MstResult player;
    player.error = ErrorCode::OK;
    player.edgeCount = 0;
    player.totalWeight = 0;
    player.connected = false;
    player.components = 0;
    for (int i = 0; i < Limits::MAX_E; ++i) {
        player.edges[i] = -1;
    }
    for (int e = 0; e < graph().edgeCount(); ++e) {
        if (!playerAccepted[e]) {
            continue;
        }
        player.edges[player.edgeCount] = e;
        ++player.edgeCount;
        player.totalWeight += graph().edge(e).weight;
    }
    UnionFind uf;
    uf.init(graph().vertexCount());
    for (int i = 0; i < player.edgeCount; ++i) {
        const Edge& e = graph().edge(player.edges[i]);
        uf.unite(e.from, e.to);
    }
    player.components = uf.components();
    player.connected = player.components == 1;
    if (!Validator::checkMst(graph(), player, message)) {
        return false;
    }
    if (player.totalWeight != reference.totalWeight) {
        message = "MST weight " + std::to_string(player.totalWeight) +
                  " is not optimal " + std::to_string(reference.totalWeight);
        return false;
    }
    message = "ok";
    return true;
}

std::string Mission3_2::explanationText() const {
    return "Prim grows a tree by the cheapest edge leaving the set";
}
