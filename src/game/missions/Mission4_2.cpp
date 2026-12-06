#include "game/missions/Mission4_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

Mission4_2::Mission4_2()
    : reference{}, group{}, cyclePos{}, assignedCount(0), conflictEdge(-1),
      choice(-1), totalMistakes(0), phase(0) {
    for (int v = 0; v < Limits::MAX_V; ++v) {
        group[v] = -1;
        cyclePos[v] = -1;
    }
}

bool Mission4_2::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (!checkReferences(defIn, message)) {
        return false;
    }
    message = "ok";
    return true;
}

bool Mission4_2::checkReferences(const LevelDef& defIn,
                                 std::string& message) const {
    quietTrace.clear();
    quietTrace.setRecord(false);
    const StageDef& first = defIn.stages[0];
    BipartiteResult model;
    if (Algo::bipartite(first.graph, model, quietTrace) != ErrorCode::OK ||
        !model.isBipartite) {
        message = "stage 1: bipartite failed";
        return false;
    }
    if (first.expectedValue != first.graph.vertexCount() ||
        first.expectedListCount != first.graph.vertexCount()) {
        message = "reference mismatch: model colouring " +
                  std::to_string(first.graph.vertexCount()) + ", level file " +
                  std::to_string(first.expectedValue);
        return false;
    }
    for (int v = 0; v < first.graph.vertexCount(); ++v) {
        if (model.color[v] != first.expectedList[v]) {
            message = "reference mismatch: colour list";
            return false;
        }
    }

    const StageDef& second = defIn.stages[1];
    BipartiteResult oddModel;
    if (Algo::bipartite(second.graph, oddModel, quietTrace) != ErrorCode::OK ||
        oddModel.isBipartite) {
        message = "stage 2: no odd cycle";
        return false;
    }
    if (oddModel.conflictEdge != second.expectedValue ||
        oddModel.oddCycleLen != second.expectedListCount) {
        message = "reference mismatch: model conflict " +
                  std::to_string(oddModel.conflictEdge) + ", level file " +
                  std::to_string(second.expectedValue);
        return false;
    }
    for (int i = 0; i < oddModel.oddCycleLen; ++i) {
        if (oddModel.oddCycle[i] != second.expectedList[i]) {
            message = "reference mismatch: odd cycle list";
            return false;
        }
    }
    return true;
}

bool Mission4_2::conflictsWithGroup(int v, int color) const {
    for (int k = 0; k < graph().adjCount(v); ++k) {
        const int e = graph().adjEdge(v, k);
        const int u = graph().other(e, v);
        if (u >= 0 && u < graph().vertexCount() && group[u] == color) {
            return true;
        }
    }
    return false;
}

bool Mission4_2::anyConflict() const {
    for (int e = 0; e < graph().edgeCount(); ++e) {
        const Edge& edge = graph().edge(e);
        if (group[edge.from] >= 0 &&
            group[edge.from] == group[edge.to]) {
            return true;
        }
    }
    return false;
}

void Mission4_2::markWrong(const char* text) {
    ++totalMistakes;
    addMistake();
    setMessage(text);
}

void Mission4_2::clickVertexOnce(int v) {
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    // Strict dial: 1st click tries A, 2nd tries B, 3rd clears. The dial always
    // advances so a blocked A step still lets the next click reach B.
    const int next = cyclePos[v] == -1 ? 0 : (cyclePos[v] == 0 ? 1 : -1);
    cyclePos[v] = next;
    if (next >= 0 && conflictsWithGroup(v, next)) {
        if (next == 0) {
            setMessage("Group A blocked — click again for B");
        } else {
            markWrong("Wrong: same group edge");
        }
        return;
    }
    const int previous = group[v];
    if (previous == next) {
        return;
    }
    group[v] = next;
    if (previous < 0 && next >= 0) {
        ++assignedCount;
    } else if (previous >= 0 && next < 0) {
        --assignedCount;
    }
    setVertexState(v, next == 0 ? VisState::FRONTIER
                                : (next == 1 ? VisState::VISITED
                                             : VisState::NORMAL));
    if (next < 0) {
        setMessage("Unassigned " + graph().vertex(v).label);
    } else {
        setMessage(graph().vertex(v).label +
                   (next == 0 ? " in group A" : " in group B"));
    }
    if (assignedCount == graph().vertexCount() && !anyConflict()) {
        advanceStage();
    }
}

void Mission4_2::forceAssign(int v, int color) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (color < -1 || color > 1) {
        return;
    }
    if (group[v] == color) {
        cyclePos[v] = color;
        return;
    }
    const int previous = group[v];
    group[v] = color;
    cyclePos[v] = color;
    if (previous < 0 && color >= 0) {
        ++assignedCount;
    } else if (previous >= 0 && color < 0) {
        --assignedCount;
    }
    setVertexState(v, color == 0 ? VisState::FRONTIER
                                 : (color == 1 ? VisState::VISITED
                                               : VisState::NORMAL));
    if (color < 0) {
        setMessage("Unassigned " + graph().vertex(v).label);
    } else {
        setMessage(graph().vertex(v).label +
                   (color == 0 ? " in group A" : " in group B"));
    }
    if (assignedCount == graph().vertexCount() && !anyConflict()) {
        advanceStage();
    }
}

void Mission4_2::advanceTo(int v, int color) {
    // Step/Run must set the model colour directly. Cycling none->A->B through
    // clickVertexOnce fails when neighbours are already coloured A: the
    // intermediate A click is rejected as a conflict and Run burns the budget.
    forceAssign(v, color);
}

void Mission4_2::advanceStage() {
    if (stageIndex() + 1 >= stageCount()) {
        finish(0);
        return;
    }
    totalMistakes = currentMistakes();
    nextStage();
}

void Mission4_2::finishStage() {
    finish(0);
}

void Mission4_2::buildStage(int stage) {
    restoreMistakes(totalMistakes);
    trace().clear();
    quietTrace.clear();
    quietTrace.setRecord(false);
    Algo::bipartite(graph(), reference, quietTrace);
    for (int v = 0; v < Limits::MAX_V; ++v) {
        group[v] = -1;
        cyclePos[v] = -1;
    }
    assignedCount = 0;
    conflictEdge = -1;
    choice = -1;
    phase = 0;
    (void)stage;
    setMessage(stage == 0 ? "One click: group A. Two clicks: group B"
                          : "Click the conflicting edge");
}

void Mission4_2::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 0) {
        return;
    }
    clickVertexOnce(v);
}

void Mission4_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 ||
        phase != 0) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (e != reference.conflictEdge) {
        markWrong("Wrong: that edge is not the conflict");
        return;
    }
    conflictEdge = e;
    setEdgeState(e, VisState::ACCEPTED);
    phase = 1;
    setMessage("Choose the group verdict");
}

void Mission4_2::onChoice(int c) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 ||
        phase != 1 || (c != 0 && c != 1)) {
        return;
    }
    if (c != 1) {
        markWrong("Wrong: the graph is not bipartite");
        return;
    }
    choice = 1;
    setMessage("Correct");
    finish(0);
}

void Mission4_2::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 1) {
        if (phase == 0) {
            onEdgeClick(reference.conflictEdge);
        } else {
            onChoice(1);
        }
        return;
    }
    for (int pass = 1; pass >= 0; --pass) {
        for (int v = 0; v < graph().vertexCount(); ++v) {
            const int wanted = reference.color[v];
            if (wanted != pass) {
                continue;
            }
            if (group[v] == wanted) {
                continue;
            }
            advanceTo(v, wanted);
            return;
        }
    }
    advanceStage();
}

void Mission4_2::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission4_2::restart() {
    totalMistakes = 0;
    MissionBase::restart();
}

void Mission4_2::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

BipartiteResult Mission4_2::playerResult(int edge) const {
    BipartiteResult result;
    result.error = ErrorCode::OK;
    result.isBipartite = edge < 0;
    result.conflictEdge = edge;
    result.oddCycleLen = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        result.color[i] = edge < 0 ? group[i] : reference.color[i];
        result.oddCycle[i] = -1;
    }
    if (edge >= 0 && edge < graph().edgeCount()) {
        const Edge& conflict = graph().edge(edge);
        result.color[conflict.from] = reference.color[conflict.to];
    }
    if (edge >= 0) {
        result.oddCycleLen = reference.oddCycleLen;
        for (int i = 0; i < reference.oddCycleLen; ++i) {
            result.oddCycle[i] = reference.oddCycle[i];
        }
    }
    return result;
}

void Mission4_2::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 ||
        phase != 1) {
        return;
    }
    out.choiceCount = 2;
    out.choices[0].text = "Bipartite";
    out.choices[0].enabled = true;
    out.choices[1].text = "Not bipartite";
    out.choices[1].enabled = true;
}

void Mission4_2::appendLine(PanelSection& section,
                            const std::string& text) const {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

void Mission4_2::fillPanels(LevelView& out) const {
    out.sectionCount = 4;
    for (int i = 0; i < out.sectionCount; ++i) {
        out.sections[i].lineCount = 0;
        out.sections[i].highlightLine = -1;
    }

    PanelSection& groups = out.sections[0];
    groups.title = "GROUPS";
    for (int v = 0; v < graph().vertexCount(); ++v) {
        const char* name = group[v] == 0 ? "A"
                           : group[v] == 1 ? "B" : "none";
        appendLine(groups, graph().vertex(v).label + ": " + name);
    }

    PanelSection& frontier = out.sections[1];
    frontier.title = "FRONTIER";
    bool any = false;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (group[v] < 0) {
            appendLine(frontier, graph().vertex(v).label);
            any = true;
        }
    }
    if (!any) {
        appendLine(frontier, "none");
    }

    PanelSection& conflict = out.sections[2];
    conflict.title = "CONFLICT";
    if (stageIndex() == 0) {
        appendLine(conflict, anyConflict() ? "same group edge" : "none");
    } else if (conflictEdge < 0) {
        appendLine(conflict, "none");
    } else {
        const Edge& edge = graph().edge(conflictEdge);
        appendLine(conflict, graph().vertex(edge.from).label + "-" +
                                 graph().vertex(edge.to).label);
    }

    PanelSection& question = out.sections[3];
    question.title = "QUESTION";
    appendLine(question, "Q " + std::to_string(stageIndex() + 1) + " of 2");
    // Short lines so the panel does not clip the prompt with "...".
    if (stageIndex() == 0) {
        appendLine(question, "One click: group A");
        appendLine(question, "Two clicks: group B");
    } else if (phase == 0) {
        appendLine(question, "Click the conflict edge");
        appendLine(question, "then choose the verdict");
    } else {
        appendLine(question, "Choose the verdict");
        appendLine(question, "Not bipartite if odd cycle");
    }
    question.highlightLine = 1;
}

bool Mission4_2::validateResult(std::string& message) {
    if (stageIndex() == 0) {
        if (assignedCount != graph().vertexCount() || anyConflict()) {
            message = "groups incomplete";
            return false;
        }
        const BipartiteResult player = playerResult(-1);
        if (!Validator::checkBipartite(graph(), player, message)) {
            return false;
        }
        message = "ok";
        return true;
    }
    if (choice != 1 || conflictEdge != reference.conflictEdge) {
        message = "conflict does not match the model";
        return false;
    }
    const BipartiteResult player = playerResult(conflictEdge);
    if (!Validator::checkBipartite(graph(), player, message)) {
        return false;
    }
    message = "ok";
    return true;
}

std::string Mission4_2::hintText() const {
    if (stageIndex() == 1) {
        if (conflictEdge < 0) {
            return "Click the conflicting edge";
        }
        return "Choose Not bipartite";
    }
    for (int pass = 1; pass >= 0; --pass) {
        for (int v = 0; v < graph().vertexCount(); ++v) {
            if (reference.color[v] == pass && group[v] != pass) {
                return "Click " + graph().vertex(v).label +
                       (pass == 0 ? " for group A" : " for group B");
            }
        }
    }
    return "Assignment complete";
}

std::string Mission4_2::complexityText() const {
    return "O(V + E) adjacency lists";
}

std::string Mission4_2::explanationText() const {
    return "Bipartite colours split every edge across two groups. An odd cycle forces one edge to join equal groups";
}
