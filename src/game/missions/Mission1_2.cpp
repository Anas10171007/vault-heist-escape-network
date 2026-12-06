#include "game/missions/Mission1_2.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "validate/Validator.h"

#include <string>

Mission1_2::Mission1_2()
    : bfsResult{}, dfsResult{}, compResult{}, cycleResult{}, stageSources{},
      queue{}, queueHead(0), queueTail(0), stackV{}, stackK{}, stackTop(-1),
      reached{}, markedComp{}, stageValid{}, totalMistakes(0), visitCount(0),
      markedGroups(0), phase(0) {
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

void Mission1_2::resetSearch() {
    queueHead = 0;
    queueTail = 0;
    stackTop = -1;
    visitCount = 0;
    markedGroups = 0;
    phase = 0;
    for (int i = 0; i < Limits::MAX_V; ++i) {
        reached[i] = false;
        markedComp[i] = false;
        queue[i] = -1;
        stackV[i] = -1;
        stackK[i] = 0;
    }
}

void Mission1_2::paintSearch() {
    const int stage = stageIndex();
    const int count = graph().vertexCount();
    for (int v = 0; v < count; ++v) {
        setVertexState(v, VisState::NORMAL);
    }
    if (stage == 0) {
        for (int i = queueHead; i < queueTail; ++i) {
            setVertexState(queue[i], VisState::FRONTIER);
        }
        for (int v = 0; v < count; ++v) {
            bool waiting = false;
            for (int i = queueHead; i < queueTail; ++i) {
                if (queue[i] == v) {
                    waiting = true;
                }
            }
            if (reached[v] && !waiting) {
                setVertexState(v, VisState::VISITED);
            }
        }
        if (queueHead < queueTail) {
            setVertexState(queue[queueHead], VisState::CURRENT);
        }
        return;
    }
    if (stage == 1) {
        for (int v = 0; v < count; ++v) {
            if (reached[v]) {
                setVertexState(v, VisState::VISITED);
            }
        }
        if (stackTop >= 0) {
            setVertexState(stackV[stackTop], VisState::CURRENT);
        } else if (stageSources[1] >= 0 && stageSources[1] < count &&
                   !reached[stageSources[1]]) {
            setVertexState(stageSources[1], VisState::CURRENT);
        }
    }
}

int Mission1_2::peekDfs() const {
    const int source = stageSources[1];
    if (visitCount == 0) {
        return source;
    }
    int top = stackTop;
    int next[Limits::MAX_V];
    int stk[Limits::MAX_V];
    for (int i = 0; i <= stackTop && i < Limits::MAX_V; ++i) {
        next[i] = stackK[i];
        stk[i] = stackV[i];
    }
    while (top >= 0) {
        const int v = stk[top];
        const int k = next[top];
        if (k < graph().adjCount(v)) {
            const int u = graph().other(graph().adjEdge(v, k), v);
            if (!reached[u]) {
                return u;
            }
            next[top] = k + 1;
            continue;
        }
        --top;
    }
    return -1;
}

void Mission1_2::acceptDfs(int v) {
    if (visitCount == 0) {
        reached[v] = true;
        stackTop = 0;
        stackV[0] = v;
        stackK[0] = 0;
        ++visitCount;
        paintSearch();
        return;
    }
    while (stackTop >= 0) {
        const int cur = stackV[stackTop];
        const int k = stackK[stackTop];
        if (k < graph().adjCount(cur)) {
            const int u = graph().other(graph().adjEdge(cur, k), cur);
            if (!reached[u]) {
                stackK[stackTop] = k + 1;
                reached[u] = true;
                ++stackTop;
                stackV[stackTop] = u;
                stackK[stackTop] = 0;
                ++visitCount;
                paintSearch();
                return;
            }
            stackK[stackTop] = k + 1;
            continue;
        }
        --stackTop;
    }
}

int Mission1_2::nextOpenVertex() const {
    for (int v = 0; v < graph().vertexCount(); ++v) {
        const int comp = compResult.comp[v];
        if (comp >= 0 && comp < Limits::MAX_V && !markedComp[comp]) {
            return v;
        }
    }
    return -1;
}

int Mission1_2::countChoiceIndex() const {
    const int start = compResult.count > 2 ? compResult.count - 2 : 1;
    return compResult.count - start;
}

void Mission1_2::noteModel(int stage) {
    std::string msg;
    bool ok = false;
    if (stage == 0) {
        ok = Validator::checkTraversal(graph(), stageSources[stage], bfsResult,
                                       msg);
    } else if (stage == 1) {
        ok = Validator::checkTraversal(graph(), stageSources[stage], dfsResult,
                                       msg);
    } else if (stage == 2) {
        ok = Validator::checkComponents(graph(), compResult, msg);
    } else {
        ok = Validator::checkCycle(graph(), cycleResult, msg);
    }
    if (stage >= 0 && stage < LevelLimits::MAX_STAGES) {
        stageValid[stage] = ok;
    }
    if (!ok) {
        setMessage(msg);
    }
}

void Mission1_2::onVertexClick(int v) {
    const int stage = stageIndex();
    if (status() != MissionStatus::PLAYING || v < 0 ||
        v >= graph().vertexCount()) {
        return;
    }
    if (stage == 0) {
        if (queueHead >= queueTail || v != queue[queueHead]) {
            markWrong("Wrong vertex, try again");
            return;
        }
        ++queueHead;
        const int adj = graph().adjCount(v);
        for (int k = 0; k < adj; ++k) {
            const int u = graph().other(graph().adjEdge(v, k), v);
            if (u < 0 || reached[u]) {
                continue;
            }
            reached[u] = true;
            queue[queueTail] = u;
            ++queueTail;
        }
        ++visitCount;
        paintSearch();
        setMessage("Correct");
        if (queueHead >= queueTail) {
            advanceStage();
        }
        return;
    }
    if (stage == 1) {
        if (v != peekDfs()) {
            markWrong("Wrong vertex, try again");
            return;
        }
        acceptDfs(v);
        setMessage("Correct");
        if (peekDfs() < 0) {
            advanceStage();
        }
        return;
    }
    if (stage != 2 || phase != 0) {
        return;
    }
    const int comp = compResult.comp[v];
    if (comp < 0 || comp >= Limits::MAX_V) {
        return;
    }
    if (markedComp[comp]) {
        markWrong("Wrong: that group is already marked");
        return;
    }
    markedComp[comp] = true;
    ++markedGroups;
    for (int u = 0; u < graph().vertexCount(); ++u) {
        if (compResult.comp[u] == comp) {
            setVertexState(u, VisState::VISITED);
        }
    }
    setMessage("Marked a group");
    if (markedGroups >= compResult.count) {
        phase = 1;
        setMessage("Enter how many groups you marked");
    }
}

void Mission1_2::onEdgeClick(int e) {
    if (status() != MissionStatus::PLAYING || stageIndex() != 3) {
        return;
    }
    if (e < 0 || e >= graph().edgeCount()) {
        return;
    }
    if (!cycleResult.hasCycle || e != cycleResult.witnessEdge) {
        markWrong("Wrong edge, try again");
        return;
    }
    setEdgeState(e, VisState::ACCEPTED);
    setMessage("Correct");
    advanceStage();
}

void Mission1_2::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 3) {
        if (c != 0) {
            return;
        }
        if (cycleResult.hasCycle) {
            markWrong("Wrong: the graph has a cycle");
            return;
        }
        setMessage("Correct");
        advanceStage();
        return;
    }
    if (stageIndex() != 2 || phase != 1 || c < 0 || c >= 6) {
        return;
    }
    const int start = compResult.count > 2 ? compResult.count - 2 : 1;
    if (start + c != compResult.count) {
        markWrong("Wrong count, try again");
        return;
    }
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
    for (int i = 0; i < LevelLimits::MAX_STAGES; ++i) {
        stageValid[i] = false;
    }
    MissionBase::restart();
}

void Mission1_2::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission1_2::buildStage(int stage) {
    restoreMistakes(totalMistakes);
    resetSearch();
    trace().clear();
    quietTrace.clear();
    quietTrace.setRecord(false);
    if (stage == 0) {
        bfsResult = TraversalResult{};
        Algo::bfs(graph(), stageSources[stage], bfsResult, quietTrace);
        const int source = stageSources[stage];
        if (source >= 0 && source < graph().vertexCount()) {
            reached[source] = true;
            queue[queueTail] = source;
            ++queueTail;
        }
        paintSearch();
    } else if (stage == 1) {
        dfsResult = TraversalResult{};
        Algo::dfs(graph(), stageSources[stage], dfsResult, quietTrace);
        paintSearch();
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
    const int stage = stageIndex();
    noteModel(stage);
    if (stage < 0 || stage >= LevelLimits::MAX_STAGES || !stageValid[stage]) {
        finish(0);
        return;
    }
    if (stage + 1 >= stageCount()) {
        finish(0);
        return;
    }
    totalMistakes = currentMistakes();
    nextStage();
}

void Mission1_2::playCorrectMove() {
    const int stage = stageIndex();
    if (stage == 0) {
        if (queueHead < queueTail) {
            onVertexClick(queue[queueHead]);
        }
        return;
    }
    if (stage == 1) {
        const int v = peekDfs();
        if (v >= 0) {
            onVertexClick(v);
        }
        return;
    }
    if (stage == 2) {
        if (phase == 0) {
            const int v = nextOpenVertex();
            if (v >= 0) {
                onVertexClick(v);
            }
            return;
        }
        onChoice(countChoiceIndex());
        return;
    }
    if (stage == 3) {
        if (cycleResult.hasCycle) {
            onEdgeClick(cycleResult.witnessEdge);
        } else {
            onChoice(0);
        }
    }
}

void Mission1_2::markWrong(const char* text) {
    ++totalMistakes;
    addMistake();
    setMessage(text);
}

void Mission1_2::fillChoices(LevelView& out) const {
    out.choiceCount = 0;
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (stageIndex() == 2 && phase == 1) {
        out.choiceCount = 6;
        const int start = compResult.count > 2 ? compResult.count - 2 : 1;
        for (int i = 0; i < 6; ++i) {
            out.choices[i].text = std::to_string(start + i);
            out.choices[i].enabled = true;
        }
        return;
    }
    if (stageIndex() == 3) {
        out.choiceCount = 1;
        out.choices[0].text = "No cycle";
        out.choices[0].enabled = true;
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
        if (queueHead >= queueTail) {
            appendLine(first, "empty");
        }
        for (int i = queueHead; i < queueTail; ++i) {
            std::string line = graph().vertex(queue[i]).label;
            if (i == queueHead) {
                line += " front";
            }
            appendLine(first, line);
        }
        if (queueHead < queueTail) {
            first.highlightLine = 0;
        }
    } else if (stage == 1) {
        first.title = "STACK";
        if (stackTop < 0) {
            appendLine(first, "empty");
        }
        for (int i = 0; i <= stackTop; ++i) {
            std::string line = graph().vertex(stackV[i]).label;
            if (i == stackTop) {
                line += " top";
            }
            appendLine(first, line);
        }
        if (stackTop >= 0) {
            first.highlightLine = stackTop;
        }
    } else if (stage == 2) {
        first.title = "COMPONENTS";
        for (int v = 0; v < graph().vertexCount(); ++v) {
            const int comp = compResult.comp[v];
            const bool marked =
                comp >= 0 && comp < Limits::MAX_V && markedComp[comp];
            appendLine(first, graph().vertex(v).label +
                                  (marked ? " marked" : " open"));
        }
        appendLine(first, "groups " + std::to_string(markedGroups));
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
    for (int i = 0; i < stageCount() && i < LevelLimits::MAX_STAGES; ++i) {
        if (!stageValid[i]) {
            message = "stage " + std::to_string(i + 1) + " was not validated";
            return false;
        }
    }
    message = "ok";
    return true;
}

std::string Mission1_2::hintText() const {
    const int stage = stageIndex();
    if (stage == 0 && queueHead < queueTail) {
        return "Click " + graph().vertex(queue[queueHead]).label;
    }
    if (stage == 1) {
        const int v = peekDfs();
        if (v >= 0 && v < graph().vertexCount()) {
            return "Click " + graph().vertex(v).label;
        }
    }
    if (stage == 2 && phase == 0) {
        const int v = nextOpenVertex();
        if (v >= 0) {
            return "Click " + graph().vertex(v).label;
        }
    }
    if (stage == 2 && phase == 1) {
        return "Choose option " + std::to_string(countChoiceIndex());
    }
    if (stage == 3 && cycleResult.hasCycle && cycleResult.witnessEdge >= 0) {
        return "Click edge " + edgeName(cycleResult.witnessEdge);
    }
    if (stage == 3 && !cycleResult.hasCycle) {
        return "Choose No cycle";
    }
    return "Step to see the next model move";
}

std::string Mission1_2::complexityText() const {
    return "O(V + E) adjacency lists";
}

std::string Mission1_2::explanationText() const {
    return "BFS uses a queue and DFS uses a stack. Components group reachable vertices. A cycle closes when an edge reaches a seen vertex";
}
