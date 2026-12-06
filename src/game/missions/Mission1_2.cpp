#include "game/missions/Mission1_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"

#include <string>

Mission1_2::Mission1_2()
    : bfsResult{}, dfsResult{}, compResult{}, cycleResult{}, stageSources{},
      totalMistakes(0), cursor(0) {
}

bool Mission1_2::init(const LevelDef& defIn, std::string& message) {
    for (int i = 0; i < defIn.stageCount && i < LevelLimits::MAX_STAGES; ++i) {
        stageSources[i] = defIn.stages[i].source;
    }
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    if (!checkStageReferences(defIn, message)) {
        return false;
    }
    message = "ok";
    return true;
}

bool Mission1_2::checkStageReferences(const LevelDef& defIn,
                                      std::string& message) const {
    quietTrace.clear();
    quietTrace.setRecord(false);
    for (int i = 0; i < defIn.stageCount && i < LevelLimits::MAX_STAGES; ++i) {
        const StageDef& stage = defIn.stages[i];
        int model = -1;
        if (i == 0) {
            TraversalResult result;
            if (Algo::bfs(stage.graph, stage.source, result, quietTrace) !=
                ErrorCode::OK) {
                message = "stage 1: bfs failed";
                return false;
            }
            model = result.orderCount;
        } else if (i == 1) {
            TraversalResult result;
            if (Algo::dfs(stage.graph, stage.source, result, quietTrace) !=
                ErrorCode::OK) {
                message = "stage 2: dfs failed";
                return false;
            }
            model = result.orderCount;
        } else if (i == 2) {
            ComponentsResult result;
            if (Algo::connectedComponents(stage.graph, result, quietTrace) !=
                ErrorCode::OK) {
                message = "stage 3: components failed";
                return false;
            }
            model = result.count;
        } else {
            CycleResult result;
            if (Algo::hasCycleUndirected(stage.graph, result, quietTrace) !=
                ErrorCode::OK) {
                message = "stage 4: cycle failed";
                return false;
            }
            model = result.witnessEdge;
        }
        if (model != stage.expectedValue) {
            message = "reference mismatch: stage " + std::to_string(i + 1) +
                      " model " + std::to_string(model) + ", level file " +
                      std::to_string(stage.expectedValue);
            return false;
        }
    }
    return true;
}

void Mission1_2::onVertexClick(int v) {
    const int stage = stageIndex();
    if (status() != MissionStatus::PLAYING || (stage != 0 && stage != 1)) {
        return;
    }
    const TraversalResult& result = stage == 0 ? bfsResult : dfsResult;
    if (cursor >= result.orderCount || v < 0 || v >= graph().vertexCount()) {
        return;
    }
    if (v != result.order[cursor]) {
        markWrong("Wrong vertex, try again");
        return;
    }
    setVertexState(v, VisState::VISITED);
    ++cursor;
    setMessage("Correct");
    if (cursor >= result.orderCount) {
        advanceStage();
    }
}

void Mission1_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 3 || cursor != 0) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (e != cycleResult.witnessEdge) {
        markWrong("Wrong edge, try again");
        return;
    }
    setEdgeState(e, VisState::ACCEPTED);
    ++cursor;
    setMessage("Correct");
    advanceStage();
}

void Mission1_2::onChoice(int c) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 2 || cursor != 0) {
        return;
    }
    if (c < 0 || c >= 6) {
        return;
    }
    const int start = compResult.count > 2 ? compResult.count - 2 : 1;
    if (start + c != compResult.count) {
        markWrong("Wrong count, try again");
        return;
    }
    ++cursor;
    setMessage("Correct");
    advanceStage();
}

void Mission1_2::step() {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    playCorrectMove();
}

void Mission1_2::run() {
    while (status() == MissionStatus::PLAYING) {
        step();
    }
}

void Mission1_2::restart() {
    totalMistakes = 0;
    MissionBase::restart();
}

void Mission1_2::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission1_2::buildStage(int stage) {
    restoreMistakes(totalMistakes);
    cursor = 0;
    trace().clear();
    quietTrace.clear();
    quietTrace.setRecord(false);
    if (stage == 0) {
        bfsResult = TraversalResult{};
        Algo::bfs(graph(), stageSources[stage], bfsResult, quietTrace);
        setVertexState(stageSources[stage], VisState::CURRENT);
    } else if (stage == 1) {
        dfsResult = TraversalResult{};
        Algo::dfs(graph(), stageSources[stage], dfsResult, quietTrace);
        setVertexState(stageSources[stage], VisState::CURRENT);
    } else if (stage == 2) {
        compResult = ComponentsResult{};
        Algo::connectedComponents(graph(), compResult, quietTrace);
    } else {
        cycleResult = CycleResult{};
        Algo::hasCycleUndirected(graph(), cycleResult, quietTrace);
    }
    setMessage("Choose correctly");
}

void Mission1_2::advanceStage() {
    if (stageIndex() + 1 >= stageCount()) {
        finish(0);
        return;
    }
    nextStage();
}

void Mission1_2::playCorrectMove() {
    const int stage = stageIndex();
    if (stage == 0 || stage == 1) {
        const TraversalResult& result = stage == 0 ? bfsResult : dfsResult;
        if (cursor >= result.orderCount) {
            return;
        }
        const int v = result.order[cursor];
        setVertexState(v, VisState::VISITED);
        ++cursor;
        setMessage("Correct");
        if (cursor >= result.orderCount) {
            advanceStage();
        }
        return;
    }
    if (stage == 2) {
        ++cursor;
        setMessage("Correct");
        advanceStage();
        return;
    }
    if (stage == 3) {
        setEdgeState(cycleResult.witnessEdge, VisState::ACCEPTED);
        ++cursor;
        setMessage("Correct");
        advanceStage();
    }
}

void Mission1_2::markWrong(const char* text) {
    ++totalMistakes;
    addMistake();
    setMessage(text);
}

void Mission1_2::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING || stageIndex() != 2) {
        return;
    }
    out.choiceCount = 6;
    const int start = compResult.count > 2 ? compResult.count - 2 : 1;
    for (int i = 0; i < 6; ++i) {
        out.choices[i].text = std::to_string(start + i);
        out.choices[i].enabled = true;
    }
}

void Mission1_2::appendLine(PanelSection& section,
                            const std::string& text) const {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

std::string Mission1_2::edgeName(int e) const {
    const Edge& edge = graph().edge(e);
    return "e" + std::to_string(e) + " " + graph().vertex(edge.from).label +
           "-" + graph().vertex(edge.to).label;
}

std::string Mission1_2::orderLine(int v, int index) const {
    std::string line = graph().vertex(v).label;
    if (index < cursor) {
        line += "V";
    }
    return line;
}

void Mission1_2::fillPanels(LevelView& out) const {
    out.sectionCount = 4;
    for (int i = 0; i < out.sectionCount; ++i) {
        out.sections[i].lineCount = 0;
        out.sections[i].highlightLine = -1;
    }

    PanelSection& first = out.sections[0];
    const int stage = stageIndex();
    if (stage == 0) {
        first.title = "QUEUE";
        for (int i = 0; i < bfsResult.orderCount; ++i) {
            appendLine(first, orderLine(bfsResult.order[i], i));
        }
    } else if (stage == 1) {
        first.title = "STACK";
        for (int i = 0; i < dfsResult.orderCount; ++i) {
            appendLine(first, orderLine(dfsResult.order[i], i));
        }
    } else if (stage == 2) {
        first.title = "COMPONENTS";
        for (int v = 0; v < graph().vertexCount(); ++v) {
            appendLine(first, graph().vertex(v).label + " -> " +
                                  std::to_string(compResult.comp[v]));
        }
    } else {
        first.title = "EDGES";
        for (int e = 0; e < graph().edgeCount(); ++e) {
            appendLine(first, edgeName(e));
        }
    }

    PanelSection& progress = out.sections[1];
    progress.title = "STAGES";
    appendLine(progress, "Stage " + std::to_string(stage + 1) + " of " +
                             std::to_string(stageCount()));

    PanelSection& mistakes = out.sections[2];
    mistakes.title = "MISTAKES";
    appendLine(mistakes, std::to_string(currentMistakes()));

    PanelSection& question = out.sections[3];
    question.title = "QUESTION";
    appendLine(question, "Q " + std::to_string(stage + 1) + " of 4");
    appendLine(question, out.objective);
    question.highlightLine = 1;
}

bool Mission1_2::validateResult(std::string& message) {
    message = "Correct";
    return true;
}

std::string Mission1_2::hintText() const {
    const int stage = stageIndex();
    if (stage == 0 && cursor < bfsResult.orderCount) {
        return "Click " + graph().vertex(bfsResult.order[cursor]).label;
    }
    if (stage == 1 && cursor < dfsResult.orderCount) {
        return "Click " + graph().vertex(dfsResult.order[cursor]).label;
    }
    if (stage == 2) {
        const int start = compResult.count - 2 > 1 ? compResult.count - 2 : 1;
        return "Choose option " + std::to_string(compResult.count - start);
    }
    if (stage == 3 && cycleResult.witnessEdge >= 0) {
        return "Click edge " + edgeName(cycleResult.witnessEdge);
    }
    return "Step to see the next model move";
}

std::string Mission1_2::complexityText() const {
    return "O(V + E) adjacency lists";
}

std::string Mission1_2::explanationText() const {
    return "BFS uses a queue and DFS uses a stack. Components group reachable vertices. A cycle closes when an edge reaches a seen vertex";
}
