#include "game/missions/Mission5_1.h"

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

Mission5_1::Mission5_1()
    : reference{}, selectedEdge{}, selectedVertex{}, mode(0),
      carriedMistakes(0) {
}

bool Mission5_1::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (reference.error != ErrorCode::OK) {
        message = "bridges algo failed on level graph";
        return false;
    }
    if (defIn.stageCount < 2) {
        message = "level 5.1 needs two stages";
        return false;
    }
    if (reference.bridgeCount != defIn.stages[0].expectedListCount) {
        message = "reference mismatch: bridge count";
        return false;
    }
    if (reference.articulationCount != defIn.stages[1].expectedListCount) {
        message = "reference mismatch: articulation count";
        return false;
    }
    message = "ok";
    return true;
}

void Mission5_1::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || mode != 1) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (selectedVertex[v]) {
        return;
    }
    if (!isTargetVertex(v)) {
        addMistake();
        setMessage("Not an articulation point");
        setVertexState(v, VisState::REJECTED);
        return;
    }
    selectedVertex[v] = true;
    setVertexState(v, VisState::ACCEPTED);
    setMessage("Marked cut vertex " + graph().vertex(v).label);
    tryAdvance();
}

void Mission5_1::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || mode != 0) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (selectedEdge[e]) {
        return;
    }
    if (!isTargetEdge(e)) {
        addMistake();
        setMessage("Not a bridge");
        setEdgeState(e, VisState::REJECTED);
        return;
    }
    selectedEdge[e] = true;
    setEdgeState(e, VisState::ACCEPTED);
    setMessage("Marked bridge e" + std::to_string(e));
    tryAdvance();
}

void Mission5_1::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (c == 0) {
        tryAdvance();
    }
}

void Mission5_1::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    selectAllCorrect();
    tryAdvance();
}

void Mission5_1::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission5_1::restart() {
    carriedMistakes = 0;
    MissionBase::restart();
}

void Mission5_1::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission5_1::buildStage(int stage) {
    restoreMistakes(carriedMistakes);
    mode = stage;
    quietTrace.clear();
    quietTrace.setRecord(false);
    reference = BridgeResult{};
    Algo::bridges(graph(), reference, quietTrace);

    if (mode == 0) {
        for (int e = 0; e < Limits::MAX_E; ++e) {
            selectedEdge[e] = false;
        }
        for (int v = 0; v < Limits::MAX_V; ++v) {
            selectedVertex[v] = false;
        }
    } else {
        for (int v = 0; v < Limits::MAX_V; ++v) {
            selectedVertex[v] = false;
        }
    }
    for (int e = 0; e < graph().edgeCount(); ++e) {
        setEdgeState(e, selectedEdge[e] ? VisState::ACCEPTED : VisState::NORMAL);
    }
    for (int v = 0; v < graph().vertexCount(); ++v) {
        setVertexState(v, VisState::NORMAL);
    }
    if (mode == 0) {
        setMessage("Click every bridge edge");
    } else {
        setMessage("Click every articulation point");
    }
    trace().clear();
}

bool Mission5_1::isTargetEdge(int e) const {
    for (int i = 0; i < reference.bridgeCount; ++i) {
        if (reference.bridges[i] == e) {
            return true;
        }
    }
    return false;
}

bool Mission5_1::isTargetVertex(int v) const {
    for (int i = 0; i < reference.articulationCount; ++i) {
        if (reference.articulation[i] == v) {
            return true;
        }
    }
    return false;
}

int Mission5_1::targetCount() const {
    return mode == 0 ? reference.bridgeCount : reference.articulationCount;
}

int Mission5_1::selectedCount() const {
    int count = 0;
    if (mode == 0) {
        for (int e = 0; e < graph().edgeCount(); ++e) {
            if (selectedEdge[e]) {
                ++count;
            }
        }
    } else {
        for (int v = 0; v < graph().vertexCount(); ++v) {
            if (selectedVertex[v]) {
                ++count;
            }
        }
    }
    return count;
}

void Mission5_1::selectAllCorrect() {
    if (mode == 0) {
        for (int i = 0; i < reference.bridgeCount; ++i) {
            const int e = reference.bridges[i];
            selectedEdge[e] = true;
            setEdgeState(e, VisState::ACCEPTED);
        }
    } else {
        for (int i = 0; i < reference.articulationCount; ++i) {
            const int v = reference.articulation[i];
            selectedVertex[v] = true;
            setVertexState(v, VisState::ACCEPTED);
        }
    }
}

void Mission5_1::tryAdvance() {
    if (selectedCount() < targetCount()) {
        return;
    }
    if (mode == 0) {
        carriedMistakes = currentMistakes();
        if (!nextStage()) {
            finish(0);
        }
        return;
    }
    finish(0);
}

void Mission5_1::fillChoices(LevelView& out) const {
    // Auto-advances when all bridges / cut vertices are marked; no extra button.
    out.choiceCount = 0;
    (void)out;
}

void Mission5_1::fillPanels(LevelView& out) const {
    out.sectionCount = 3;

    PanelSection& targets = out.sections[0];
    targets.title = mode == 0 ? "EDGES" : "VERTICES";
    targets.lineCount = 0;
    targets.highlightLine = -1;
    if (mode == 0) {
        for (int e = 0; e < graph().edgeCount(); ++e) {
            const Edge& edge = graph().edge(e);
            std::string line = "e" + std::to_string(e) + " " +
                               graph().vertex(edge.from).label + "-" +
                               graph().vertex(edge.to).label;
            if (selectedEdge[e]) {
                line += " picked";
            }
            appendLine(targets, line);
        }
    } else {
        for (int v = 0; v < graph().vertexCount(); ++v) {
            std::string line = graph().vertex(v).label;
            if (selectedVertex[v]) {
                line += " picked";
            }
            appendLine(targets, line);
        }
    }

    PanelSection& disc = out.sections[1];
    disc.title = "DISC / LOW";
    disc.lineCount = 0;
    disc.highlightLine = -1;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        appendLine(disc, graph().vertex(v).label + " d" +
                             std::to_string(reference.disc[v]) + " low" +
                             std::to_string(reference.low[v]));
    }

    PanelSection& help = out.sections[2];
    help.title = "HELP";
    help.lineCount = 0;
    help.highlightLine = -1;
    appendLine(help, "Marked " + std::to_string(selectedCount()));
    appendLine(help, "Use disc and low");
}

bool Mission5_1::validateResult(std::string& message) {
    if (!Validator::checkBridges(graph(), reference, message)) {
        return false;
    }
    for (int i = 0; i < reference.bridgeCount; ++i) {
        if (!selectedEdge[reference.bridges[i]]) {
            message = "missing bridge";
            return false;
        }
    }
    for (int i = 0; i < reference.articulationCount; ++i) {
        if (!selectedVertex[reference.articulation[i]]) {
            message = "missing articulation point";
            return false;
        }
    }
    message = "ok";
    return true;
}

std::string Mission5_1::explanationText() const {
    return "Bridges and articulation points are the city weak spots";
}
