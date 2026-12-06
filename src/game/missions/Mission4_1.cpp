#include "game/missions/Mission4_1.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

Mission4_1::Mission4_1()
    : reference{}, indegree{}, emitted{}, playerOrder{}, orderCount(0),
      totalMistakes(0), phase(0), impossible(false) {
}

bool Mission4_1::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (!checkReferences(defIn, message)) {
        return false;
    }
    message = "ok";
    return true;
}

bool Mission4_1::checkReferences(const LevelDef& defIn,
                                 std::string& message) const {
    quietTrace.clear();
    quietTrace.setRecord(false);
    const StageDef& first = defIn.stages[0];
    TopoResult model;
    if (Algo::kahn(first.graph, model, quietTrace) != ErrorCode::OK ||
        model.hasCycle || model.orderCount != first.graph.vertexCount()) {
        message = "stage 1: kahn failed on a DAG";
        return false;
    }
    if (model.orderCount != first.expectedValue ||
        model.orderCount != first.expectedListCount) {
        message = "reference mismatch: model order " +
                  std::to_string(model.orderCount) + ", level file " +
                  std::to_string(first.expectedValue);
        return false;
    }
    TopoResult listed;
    listed.error = ErrorCode::OK;
    listed.hasCycle = false;
    listed.leftoverCount = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        listed.order[i] = -1;
        listed.leftover[i] = -1;
    }
    for (int i = 0; i < first.expectedListCount; ++i) {
        listed.order[i] = first.expectedList[i];
    }
    listed.orderCount = first.expectedListCount;
    if (!Validator::checkTopo(first.graph, listed, message)) {
        message = "reference mismatch: expected order is not topological";
        return false;
    }

    const StageDef& second = defIn.stages[1];
    TopoResult cycleModel;
    if (Algo::kahn(second.graph, cycleModel, quietTrace) != ErrorCode::OK ||
        !cycleModel.hasCycle) {
        message = "stage 2: kahn found no cycle";
        return false;
    }
    if (cycleModel.orderCount != second.expectedValue ||
        cycleModel.leftoverCount != second.expectedListCount) {
        message = "reference mismatch: model placed " +
                  std::to_string(cycleModel.orderCount) + ", level file " +
                  std::to_string(second.expectedValue);
        return false;
    }
    for (int i = 0; i < cycleModel.leftoverCount; ++i) {
        if (cycleModel.leftover[i] != second.expectedList[i]) {
            message = "reference mismatch: leftover list";
            return false;
        }
    }
    return true;
}

bool Mission4_1::hasPendingZero() const {
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (!emitted[v] && indegree[v] == 0) {
            return true;
        }
    }
    return false;
}

int Mission4_1::nextZeroVertex() const {
    if (orderCount < reference.orderCount) {
        const int preferred = reference.order[orderCount];
        if (preferred >= 0 && preferred < graph().vertexCount() &&
            !emitted[preferred] && indegree[preferred] == 0) {
            return preferred;
        }
    }
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (!emitted[v] && indegree[v] == 0) {
            return v;
        }
    }
    return -1;
}

void Mission4_1::emitVertex(int v) {
    emitted[v] = true;
    playerOrder[orderCount] = v;
    ++orderCount;
    setVertexState(v, VisState::VISITED);
    const int count = graph().adjCount(v);
    for (int k = 0; k < count; ++k) {
        const int e = graph().adjEdge(v, k);
        const int u = graph().other(e, v);
        if (u < 0 || u >= graph().vertexCount() || emitted[u]) {
            continue;
        }
        --indegree[u];
        if (indegree[u] == 0) {
            setVertexState(u, VisState::FRONTIER);
        }
    }
    setMessage("Placed " + graph().vertex(v).label);
    if (orderCount == graph().vertexCount()) {
        advanceStage();
    } else if (!hasPendingZero()) {
        phase = 1;
        setMessage("No vertex has in-degree 0");
    }
}

void Mission4_1::advanceStage() {
    if (stageIndex() + 1 >= stageCount()) {
        finish(0);
        return;
    }
    totalMistakes = currentMistakes();
    nextStage();
}

void Mission4_1::finishStage() {
    finish(0);
}

void Mission4_1::markWrong(const char* text) {
    ++totalMistakes;
    addMistake();
    setMessage(text);
}

void Mission4_1::buildStage(int stage) {
    restoreMistakes(totalMistakes);
    trace().clear();
    quietTrace.clear();
    quietTrace.setRecord(false);
    Algo::kahn(graph(), reference, quietTrace);
    for (int v = 0; v < Limits::MAX_V; ++v) {
        indegree[v] = 0;
        emitted[v] = false;
        playerOrder[v] = -1;
    }
    for (int v = 0; v < graph().vertexCount(); ++v) {
        indegree[v] = graph().inDegree(v);
    }
    orderCount = 0;
    phase = 0;
    impossible = false;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (indegree[v] == 0) {
            setVertexState(v, VisState::FRONTIER);
        }
    }
    (void)stage;
    setMessage("Click a vertex with in-degree 0");
}

void Mission4_1::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || phase != 0) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (emitted[v] || indegree[v] != 0) {
        markWrong("Wrong: in-degree is not 0");
        return;
    }
    emitVertex(v);
}

void Mission4_1::onChoice(int c) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 ||
        phase != 1 || (c != 0 && c != 1)) {
        return;
    }
    if (c != 0) {
        markWrong("Wrong: no vertex can be placed");
        return;
    }
    impossible = true;
    setMessage("Correct");
    finish(0);
}

void Mission4_1::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (phase == 1) {
        onChoice(0);
        return;
    }
    const int v = nextZeroVertex();
    if (v >= 0) {
        emitVertex(v);
        return;
    }
    phase = 1;
    setMessage("No vertex has in-degree 0");
}

void Mission4_1::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission4_1::restart() {
    totalMistakes = 0;
    MissionBase::restart();
}

void Mission4_1::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

TopoResult Mission4_1::playerResult() const {
    TopoResult result;
    result.error = ErrorCode::OK;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        result.order[i] = -1;
        result.leftover[i] = -1;
    }
    for (int i = 0; i < orderCount; ++i) {
        result.order[i] = playerOrder[i];
    }
    result.orderCount = orderCount;
    result.hasCycle = phase == 1 || impossible ||
                      orderCount < graph().vertexCount();
    result.leftoverCount = 0;
    if (result.hasCycle) {
        for (int v = 0; v < graph().vertexCount(); ++v) {
            if (!emitted[v]) {
                result.leftover[result.leftoverCount] = v;
                ++result.leftoverCount;
            }
        }
    }
    return result;
}

void Mission4_1::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING || stageIndex() != 1 ||
        phase != 1) {
        return;
    }
    out.choiceCount = 2;
    out.choices[0].text = "Impossible";
    out.choices[0].enabled = true;
    out.choices[1].text = "Keep going";
    out.choices[1].enabled = true;
}

void Mission4_1::appendLine(PanelSection& section,
                            const std::string& text) const {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

void Mission4_1::fillPanels(LevelView& out) const {
    out.sectionCount = 4;
    for (int i = 0; i < out.sectionCount; ++i) {
        out.sections[i].lineCount = 0;
        out.sections[i].highlightLine = -1;
    }

    PanelSection& indegrees = out.sections[0];
    indegrees.title = "IN-DEGREE";
    for (int v = 0; v < graph().vertexCount(); ++v) {
        appendLine(indegrees, graph().vertex(v).label + ": " +
                                  std::to_string(indegree[v]));
    }

    PanelSection& ready = out.sections[1];
    ready.title = "QUEUE";
    bool any = false;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        if (!emitted[v] && indegree[v] == 0) {
            appendLine(ready, graph().vertex(v).label);
            any = true;
        }
    }
    if (!any) {
        appendLine(ready, "none");
    }

    PanelSection& order = out.sections[2];
    order.title = "ORDER";
    if (orderCount == 0) {
        appendLine(order, "none");
    } else {
        for (int i = 0; i < orderCount; ++i) {
            appendLine(order, graph().vertex(playerOrder[i]).label);
        }
    }

    PanelSection& question = out.sections[3];
    question.title = "QUESTION";
    appendLine(question, "Q " + std::to_string(stageIndex() + 1) + " of 2");
    appendLine(question, out.objective);
    question.highlightLine = 1;
}

bool Mission4_1::validateResult(std::string& message) {
    const TopoResult player = playerResult();
    if (!Validator::checkTopo(graph(), player, message)) {
        return false;
    }
    if (stageIndex() == 0) {
        if (orderCount != graph().vertexCount()) {
            message = "order incomplete";
            return false;
        }
    } else {
        if (!impossible || orderCount != reference.orderCount ||
            player.leftoverCount != reference.leftoverCount) {
            message = "cycle answer does not match the model";
            return false;
        }
        for (int i = 0; i < player.leftoverCount; ++i) {
            if (player.leftover[i] != reference.leftover[i]) {
                message = "leftover does not match the model";
                return false;
            }
        }
    }
    message = "ok";
    return true;
}

std::string Mission4_1::hintText() const {
    if (phase == 1) {
        return "Choose Impossible";
    }
    const int v = nextZeroVertex();
    if (v >= 0) {
        return "Click " + graph().vertex(v).label;
    }
    return "No vertex has in-degree 0";
}

std::string Mission4_1::complexityText() const {
    return "O(V + E) adjacency lists";
}

std::string Mission4_1::explanationText() const {
    return "Kahn places vertices with in-degree 0. If none remain before all are placed, the graph has a directed cycle";
}
