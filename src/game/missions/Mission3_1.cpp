#include "game/missions/Mission3_1.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "util/Sort.h"
#include "validate/Validator.h"

#include <string>

static void appendLine(PanelSection& section, const std::string& text) {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

Mission3_1::Mission3_1()
    : reference{}, components(), sortedIds{}, shouldAccept{}, playerAccepted{},
      sortedCount(0), cursor(0), acceptedWeight(0) {
}

bool Mission3_1::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (reference.error != ErrorCode::OK) {
        message = "Kruskal failed on level graph";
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

void Mission3_1::onVertexClick(int v) {
    (void)v;
}

void Mission3_1::onEdgeClick(int e) {
    (void)e;
}

void Mission3_1::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (c != 0 && c != 1) {
        return;
    }
    const bool wantAccept = (c == 0);
    if (cursor >= sortedCount) {
        return;
    }
    const int edgeId = sortedIds[cursor];
    if (wantAccept == shouldAccept[edgeId]) {
        decide(wantAccept);
    } else {
        addMistake();
        setMessage(wantAccept ? "Wrong: that edge closes a cycle"
                              : "Wrong: that edge is needed");
    }
}

void Mission3_1::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (cursor >= sortedCount) {
        finish(acceptedWeight);
        return;
    }
    decide(shouldAccept[sortedIds[cursor]]);
}

void Mission3_1::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission3_1::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission3_1::buildStage(int stage) {
    (void)stage;
    quietTrace.clear();
    quietTrace.setRecord(false);
    reference = MstResult{};
    Algo::kruskal(graph(), reference, quietTrace);

    sortedCount = graph().edgeCount();
    int weights[Limits::MAX_E];
    int scratch[Limits::MAX_E];
    for (int i = 0; i < sortedCount; ++i) {
        sortedIds[i] = i;
        weights[i] = graph().edge(i).weight;
        shouldAccept[i] = false;
        playerAccepted[i] = false;
        setEdgeState(i, VisState::NORMAL);
    }
    Sort::mergeSortByWeight(sortedIds, weights, scratch, sortedCount);
    for (int i = 0; i < reference.edgeCount; ++i) {
        const int id = reference.edges[i];
        if (id >= 0 && id < sortedCount) {
            shouldAccept[id] = true;
        }
    }
    cursor = 0;
    acceptedWeight = 0;
    rebuildComponents();
    if (sortedCount > 0) {
        setEdgeState(sortedIds[0], VisState::CURRENT);
    }
    setMessage("Accept if the ends are in different components");
    trace().clear();
}

void Mission3_1::decide(bool accept) {
    if (cursor >= sortedCount) {
        finish(acceptedWeight);
        return;
    }
    const int edgeId = sortedIds[cursor];
    const Edge& e = graph().edge(edgeId);
    if (accept) {
        playerAccepted[edgeId] = true;
        acceptedWeight += e.weight;
        components.unite(e.from, e.to);
        setEdgeState(edgeId, VisState::ACCEPTED);
        setMessage("Accepted e" + std::to_string(edgeId));
    } else {
        playerAccepted[edgeId] = false;
        setEdgeState(edgeId, VisState::REJECTED);
        setMessage("Rejected e" + std::to_string(edgeId));
    }
    ++cursor;
    if (cursor < sortedCount) {
        setEdgeState(sortedIds[cursor], VisState::CURRENT);
    }
    if (cursor >= sortedCount) {
        finish(acceptedWeight);
    }
}

void Mission3_1::rebuildComponents() {
    components.init(graph().vertexCount());
}

void Mission3_1::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING || cursor >= sortedCount) {
        return;
    }
    out.choiceCount = 2;
    out.choices[0].text = "Accept";
    out.choices[0].enabled = true;
    out.choices[1].text = "Reject";
    out.choices[1].enabled = true;
}

std::string Mission3_1::edgeLabel(int edgeId) const {
    const Edge& e = graph().edge(edgeId);
    return "e" + std::to_string(edgeId) + " " + graph().vertex(e.from).label +
           "-" + graph().vertex(e.to).label + " w" +
           std::to_string(e.weight);
}

void Mission3_1::fillPanels(LevelView& out) const {
    out.sectionCount = 4;

    PanelSection& order = out.sections[0];
    order.title = "EDGE ORDER";
    order.lineCount = 0;
    order.highlightLine = -1;
    for (int i = 0; i < sortedCount; ++i) {
        std::string line = edgeLabel(sortedIds[i]);
        if (i == cursor && status() == MissionStatus::PLAYING) {
            line += " >";
            order.highlightLine = order.lineCount;
        }
        appendLine(order, line);
    }

    PanelSection& comps = out.sections[1];
    comps.title = "COMPONENTS";
    comps.lineCount = 0;
    comps.highlightLine = -1;
    UnionFind live;
    live.init(graph().vertexCount());
    for (int i = 0; i < cursor; ++i) {
        const int id = sortedIds[i];
        if (playerAccepted[id]) {
            const Edge& e = graph().edge(id);
            live.unite(e.from, e.to);
        }
    }
    for (int v = 0; v < graph().vertexCount(); ++v) {
        appendLine(comps, graph().vertex(v).label + " -> " +
                              std::to_string(live.find(v)));
    }

    PanelSection& chosen = out.sections[2];
    chosen.title = "CHOSEN";
    chosen.lineCount = 0;
    chosen.highlightLine = -1;
    appendLine(chosen, "weight " + std::to_string(acceptedWeight));
    for (int i = 0; i < sortedCount; ++i) {
        const int id = sortedIds[i];
        if (playerAccepted[id]) {
            appendLine(chosen, edgeLabel(id));
        }
    }

    PanelSection& help = out.sections[3];
    help.title = "HELP";
    help.lineCount = 0;
    help.highlightLine = -1;
    appendLine(help, "Accept joins different sets");
    appendLine(help, "Reject if same component");
    appendLine(help, "Step plays the correct choice");
}

bool Mission3_1::validateResult(std::string& message) {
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

std::string Mission3_1::explanationText() const {
    return "Kruskal takes edges by weight and keeps those that join sets";
}
