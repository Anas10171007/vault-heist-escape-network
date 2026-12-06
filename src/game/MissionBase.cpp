#include "game/MissionBase.h"

MissionBase::MissionBase()
    : level{}, stageIdx(0), stepIdx(0), statusValue(MissionStatus::PLAYING),
      starsValue(0), vstate{}, estate{}, scoreManager(), traceObj(),
      messageValue(), referenceValue(), explanationValue() {
}

MissionBase::~MissionBase() {
}

bool MissionBase::init(const LevelDef& defIn, std::string& message) {
    if (defIn.stageCount < 1 || defIn.stageCount > LevelLimits::MAX_STAGES) {
        message = "no stages";
        return false;
    }
    level = defIn;
    stageIdx = 0;
    resetRun();
    beginStage();
    message = "ok";
    return true;
}

int MissionBase::stageIndex() const {
    return stageIdx;
}

int MissionBase::stageCount() const {
    return level.stageCount;
}

int MissionBase::stepIndex() const {
    return stepIdx;
}

int MissionBase::traceSize() const {
    return traceObj.size();
}

const Graph& MissionBase::graph() const {
    return currentGraph();
}

void MissionBase::step() {
    if (statusValue != MissionStatus::PLAYING) {
        return;
    }
    if (stepIdx < traceObj.size()) {
        applyStep(traceObj.at(stepIdx));
        ++stepIdx;
    }
    if (stepIdx >= traceObj.size()) {
        finish(level.stages[stageIdx].expectedValue);
    }
}

void MissionBase::run() {
    while (statusValue == MissionStatus::PLAYING) {
        step();
    }
}

void MissionBase::restart() {
    stageIdx = 0;
    resetRun();
    beginStage();
}

int MissionBase::status() const {
    return statusValue;
}

void MissionBase::view(LevelView& out) const {
    out.clear();
    const Graph& g = currentGraph();
    out.vertexCount = g.vertexCount();
    for (int i = 0; i < out.vertexCount; ++i) {
        const Vertex& v = g.vertex(i);
        out.vx[i] = v.x;
        out.vy[i] = v.y;
        out.vlabel[i] = v.label;
        out.vstate[i] = vstate[i];
    }
    out.edgeCount = g.edgeCount();
    for (int i = 0; i < out.edgeCount; ++i) {
        const Edge& e = g.edge(i);
        out.efrom[i] = e.from;
        out.eto[i] = e.to;
        out.eweight[i] = e.weight;
        out.estate[i] = estate[i];
        out.edirected[i] = e.directed;
        out.eoffset[i] = 0;
        out.eshowWeight[i] = true;
    }
    out.title = level.title;
    out.objective = level.stages[stageIdx].prompt;
    out.heat = scoreManager.heat();
    out.capacity = scoreManager.capacity();
    out.mistakes = scoreManager.mistakes();
    out.mistakeBudget = level.mistakeBudget;
    out.status = statusValue;
    out.stars = starsValue;
    out.referenceAnswer = referenceValue;
    out.explanation = explanationValue;
    out.complexity = complexityText();
    out.message = messageValue;
    fillPanels(out);
}

void MissionBase::onVertexClick(int v) {
    (void)v;
}

void MissionBase::onEdgeClick(int e) {
    (void)e;
}

void MissionBase::onChoice(int c) {
    (void)c;
}

void MissionBase::applyStep(const Step& step) {
    const int a = step.a;
    if (step.kind == StepKind::ENQUEUE || step.kind == StepKind::PUSH ||
        step.kind == StepKind::DISCOVER) {
        if (a >= 0 && a < currentGraph().vertexCount()) {
            setVertexState(a, VisState::FRONTIER);
        }
    } else if (step.kind == StepKind::DEQUEUE || step.kind == StepKind::VISIT ||
               step.kind == StepKind::SETTLE) {
        if (a >= 0 && a < currentGraph().vertexCount()) {
            setVertexState(a, VisState::VISITED);
        }
    } else if (step.kind == StepKind::EDGE_ACCEPT) {
        if (a >= 0 && a < currentGraph().edgeCount()) {
            setEdgeState(a, VisState::ACCEPTED);
        }
    } else if (step.kind == StepKind::EDGE_REJECT) {
        if (a >= 0 && a < currentGraph().edgeCount()) {
            setEdgeState(a, VisState::REJECTED);
        }
    } else if (step.kind == StepKind::RELAX) {
        if (a >= 0 && a < currentGraph().edgeCount()) {
            setEdgeState(a, VisState::CURRENT);
        }
    }
    messageValue = step.text;
}

void MissionBase::fillPanels(LevelView& out) const {
    out.sectionCount = 1;
    out.sections[0].title = "STEP";
    out.sections[0].lineCount = 1;
    out.sections[0].lines[0] = "step " + std::to_string(stepIdx) + " of " +
                               std::to_string(traceObj.size());
    out.sections[0].highlightLine = -1;
}

bool MissionBase::validateResult(std::string& message) {
    message = "ok";
    return true;
}

std::string MissionBase::explanationText() const {
    return "";
}

std::string MissionBase::hint() {
    if (statusValue != MissionStatus::PLAYING) {
        return "Mission already finished";
    }
    addMistake();
    const std::string text = hintText();
    setMessage(text);
    return text;
}

std::string MissionBase::hintText() const {
    return "Step to see the next model move";
}

std::string MissionBase::complexityText() const {
    return "";
}

Trace& MissionBase::trace() {
    return traceObj;
}

void MissionBase::setVertexState(int v, int state) {
    if (v < 0 || v >= Limits::MAX_V) {
        return;
    }
    vstate[v] = state;
}

void MissionBase::setEdgeState(int e, int state) {
    if (e < 0 || e >= Limits::MAX_E) {
        return;
    }
    estate[e] = state;
}

int MissionBase::vertexState(int v) const {
    if (v < 0 || v >= Limits::MAX_V) {
        return VisState::NORMAL;
    }
    return vstate[v];
}

int MissionBase::edgeState(int e) const {
    if (e < 0 || e >= Limits::MAX_E) {
        return VisState::NORMAL;
    }
    return estate[e];
}

void MissionBase::addMistake() {
    scoreManager.addMistake();
    if (scoreManager.isFailed()) {
        statusValue = MissionStatus::FAILED;
    }
}

int MissionBase::currentMistakes() const {
    return scoreManager.mistakes();
}

void MissionBase::restoreMistakes(int count) {
    for (int i = 0; i < count; ++i) {
        scoreManager.addMistake();
    }
    if (scoreManager.isFailed()) {
        statusValue = MissionStatus::FAILED;
    }
}

void MissionBase::addRouteHeat(int n) {
    scoreManager.addRouteHeat(n);
}

ScoreManager& MissionBase::score() {
    return scoreManager;
}

void MissionBase::setMessage(const std::string& text) {
    messageValue = text;
}

bool MissionBase::nextStage() {
    if (stageIdx + 1 >= level.stageCount) {
        return false;
    }
    ++stageIdx;
    resetRun();
    beginStage();
    return true;
}

void MissionBase::finish(int cost) {
    std::string message;
    const bool valid = validateResult(message);
    starsValue = scoreManager.stars(valid, cost);
    if (valid && !scoreManager.isFailed()) {
        statusValue = MissionStatus::SUCCESS;
    } else {
        statusValue = MissionStatus::FAILED;
    }
    referenceValue = level.stages[level.stageCount - 1].expectedText;
    explanationValue = explanationText();
    messageValue = message;
}

void MissionBase::beginStage() {
    traceObj.clear();
    resetStates();
    stepIdx = 0;
    scoreManager.init(level.scoreMode, level.stages[0].expectedValue,
                      level.mistakeBudget, level.mistakePenalty);
    buildStage(stageIdx);
}

void MissionBase::resetStates() {
    for (int i = 0; i < Limits::MAX_V; ++i) {
        vstate[i] = VisState::NORMAL;
    }
    for (int i = 0; i < Limits::MAX_E; ++i) {
        estate[i] = VisState::NORMAL;
    }
}

void MissionBase::resetRun() {
    stepIdx = 0;
    statusValue = MissionStatus::PLAYING;
    starsValue = 0;
    messageValue.clear();
    referenceValue.clear();
    explanationValue.clear();
    traceObj.clear();
    resetStates();
}

const Graph& MissionBase::currentGraph() const {
    return level.stages[stageIdx].graph;
}
