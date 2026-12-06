#include "game/missions/Mission1_1.h"

#include "algo/Trace.h"
#include "graph/Graph.h"

#include <string>

static void appendPanelLine(PanelSection& section, const std::string& text) {
    if (section.lineCount >= PanelSection::MAX_LINES) {
        return;
    }
    section.lines[section.lineCount] = text;
    ++section.lineCount;
}

Mission1_1::Mission1_1()
    : question(0), rejectedVertex(-1) {
}

bool Mission1_1::init(const LevelDef& defIn, std::string& message) {
    if (!MissionBase::init(defIn, message)) {
        return false;
    }
    const int modelDegree = degreeAnswer();
    const int fileValue = defIn.stages[0].expectedValue;
    if (modelDegree != fileValue) {
        message = "reference mismatch: model degree " + std::to_string(modelDegree) +
                  ", level file " + std::to_string(fileValue);
        return false;
    }
    message = "ok";
    return true;
}

void Mission1_1::onVertexClick(int v) {
    if (status() != MissionStatus::PLAYING || question != 1) {
        return;
    }
    if (v < 0 || v >= graph().vertexCount()) {
        return;
    }
    clearRejected();
    if (isNeighbourOfZero(v)) {
        setVertexState(v, VisState::VISITED);
        question = 2;
        markStreetFrontier();
        setMessage("Correct");
        return;
    }
    rejectedVertex = v;
    setVertexState(v, VisState::REJECTED);
    markWrong();
}

void Mission1_1::onEdgeClick(int e) {
    (void)e;
}

void Mission1_1::onChoice(int c) {
    if (status() != MissionStatus::PLAYING) {
        return;
    }
    if (question == 0) {
        if (c < 0 || c >= 6) {
            return;
        }
        const int answer = degreeAnswer();
        if (c == numericCorrectIndex(answer)) {
            setMessage("Correct");
            question = 1;
            resetVertexStates();
        } else {
            markWrong();
        }
        return;
    }
    if (question == 2) {
        if (c < 0 || c > 1) {
            return;
        }
        int a = 0;
        int b = 0;
        streetPair(a, b);
        const int answer = edgeBetween(a, b) ? 0 : 1;
        if (c == answer) {
            setMessage("Correct");
            clearStreetFrontier();
            question = 3;
        } else {
            markWrong();
        }
        return;
    }
    if (question == 3) {
        if (c < 0 || c >= 6) {
            return;
        }
        const int answer = edgeAnswer();
        if (c == numericCorrectIndex(answer)) {
            setMessage("Correct");
            question = 4;
            finish(0);
        } else {
            markWrong();
        }
    }
}

void Mission1_1::view(LevelView& out) const {
    MissionBase::view(out);
    fillChoices(out);
}

void Mission1_1::buildStage(int stage) {
    (void)stage;
    question = 0;
    rejectedVertex = -1;
    trace().clear();
    trace().append(StepKind::VISIT, topDegreeVertex(), 0, 0, 0, "Correct");
    trace().append(StepKind::VISIT, neighbourAnswer(), 0, 0, 0, "Correct");
    int a = 0;
    int b = 0;
    streetPair(a, b);
    trace().append(StepKind::VISIT, a, b, 0, 0, "Correct");
    trace().append(StepKind::VISIT, -1, 0, 0, 0, "Correct");
    trace().append(StepKind::DONE, -1, 0, 0, 0, "Correct");
    resetVertexStates();
    const int top = topDegreeVertex();
    if (top >= 0) {
        setVertexState(top, VisState::FRONTIER);
    }
}

void Mission1_1::applyStep(const Step& step) {
    if (step.kind == StepKind::VISIT) {
        if (question == 0) {
            question = 1;
            resetVertexStates();
        } else if (question == 1) {
            clearRejected();
            if (step.a >= 0 && step.a < graph().vertexCount()) {
                setVertexState(step.a, VisState::VISITED);
            }
            question = 2;
            markStreetFrontier();
        } else if (question == 2) {
            clearStreetFrontier();
            question = 3;
        } else if (question == 3) {
            question = 4;
        }
        setMessage("Correct");
        return;
    }
    if (step.kind == StepKind::DONE) {
        setMessage("Correct");
    }
}

void Mission1_1::fillPanels(LevelView& out) const {
    out.sectionCount = 4;

    PanelSection& adjacency = out.sections[0];
    adjacency.title = "ADJACENCY";
    adjacency.lineCount = 0;
    adjacency.highlightLine = -1;
    const int vertexCount = graph().vertexCount();
    for (int v = 0; v < vertexCount; ++v) {
        std::string line = graph().vertex(v).label + ":";
        const int count = graph().adjCount(v);
        if (count == 0) {
            line += " -";
        }
        for (int k = 0; k < count; ++k) {
            const int edgeId = graph().adjEdge(v, k);
            const int other = graph().other(edgeId, v);
            if (other >= 0 && other < vertexCount) {
                line += " " + graph().vertex(other).label;
            }
        }
        appendPanelLine(adjacency, line);
    }

    PanelSection& matrix = out.sections[1];
    matrix.title = "MATRIX";
    matrix.lineCount = 0;
    matrix.highlightLine = -1;
    int weights[Limits::MAX_V][Limits::MAX_V];
    graph().toMatrix(weights);
    std::string header = "  ";
    for (int v = 0; v < vertexCount; ++v) {
        if (v > 0) {
            header += " ";
        }
        header += graph().vertex(v).label;
    }
    appendPanelLine(matrix, header);
    for (int row = 0; row < vertexCount; ++row) {
        std::string line = graph().vertex(row).label;
        for (int col = 0; col < vertexCount; ++col) {
            line += " ";
            if (weights[row][col] == Limits::NO_EDGE) {
                line += "-";
            } else {
                line += std::to_string(weights[row][col]);
            }
        }
        appendPanelLine(matrix, line);
    }

    PanelSection& edges = out.sections[2];
    edges.title = "EDGES";
    edges.lineCount = 0;
    edges.highlightLine = -1;
    for (int e = 0; e < graph().edgeCount(); ++e) {
        const Edge& edge = graph().edge(e);
        std::string line = "e" + std::to_string(e) + ": " +
                           graph().vertex(edge.from).label;
        line += edge.directed ? ">" : "-";
        line += graph().vertex(edge.to).label;
        line += " w" + std::to_string(edge.weight);
        appendPanelLine(edges, line);
    }

    PanelSection& questionSection = out.sections[3];
    questionSection.title = "QUESTION";
    questionSection.lineCount = 0;
    questionSection.highlightLine = 1;
    const int shown = question < 3 ? question : 3;
    appendPanelLine(questionSection, "Q " + std::to_string(shown + 1) + " of 4");
    appendPanelLine(questionSection, questionPrompt());
}

bool Mission1_1::validateResult(std::string& message) {
    message = "Correct";
    return true;
}

std::string Mission1_1::hintText() const {
    if (question == 0 || question == 3) {
        const int answer = question == 0 ? degreeAnswer() : edgeAnswer();
        return "Choose option " + std::to_string(numericCorrectIndex(answer));
    }
    if (question == 1) {
        return "Click " + vertexLabel(neighbourAnswer());
    }
    if (question == 2) {
        int a = 0;
        int b = 0;
        streetPair(a, b);
        return edgeBetween(a, b) ? "Choose option 0" : "Choose option 1";
    }
    return "Click the correct answer";
}

std::string Mission1_1::complexityText() const {
    return "O(V + E) adjacency lists";
}

std::string Mission1_1::explanationText() const {
    return "Degree counts the streets at a district. The adjacency list, the matrix and the edge list describe the same graph.";
}

int Mission1_1::topDegreeVertex() const {
    int best = -1;
    int bestDegree = -1;
    for (int v = 0; v < graph().vertexCount(); ++v) {
        const int degree = graph().degree(v);
        if (degree > bestDegree) {
            best = v;
            bestDegree = degree;
        }
    }
    return best;
}

int Mission1_1::neighbourAnswer() const {
    for (int v = 1; v < graph().vertexCount(); ++v) {
        if (isNeighbourOfZero(v)) {
            return v;
        }
    }
    return -1;
}

bool Mission1_1::isNeighbourOfZero(int v) const {
    if (v <= 0) {
        return false;
    }
    for (int e = 0; e < graph().edgeCount(); ++e) {
        const Edge& edge = graph().edge(e);
        if (edge.directed) {
            if (edge.from == 0 && edge.to == v) {
                return true;
            }
        } else if ((edge.from == 0 && edge.to == v) ||
                   (edge.from == v && edge.to == 0)) {
            return true;
        }
    }
    return false;
}

void Mission1_1::streetPair(int& a, int& b) const {
    for (int first = 0; first < graph().vertexCount(); ++first) {
        for (int second = first + 1; second < graph().vertexCount(); ++second) {
            if (!edgeBetween(first, second)) {
                a = first;
                b = second;
                return;
            }
        }
    }
    a = 0;
    b = graph().vertexCount() > 1 ? 1 : 0;
}

bool Mission1_1::edgeBetween(int a, int b) const {
    for (int e = 0; e < graph().edgeCount(); ++e) {
        const Edge& edge = graph().edge(e);
        if ((edge.from == a && edge.to == b) ||
            (edge.from == b && edge.to == a)) {
            return true;
        }
    }
    return false;
}

int Mission1_1::degreeAnswer() const {
    const int v = topDegreeVertex();
    return v >= 0 ? graph().degree(v) : 0;
}

int Mission1_1::edgeAnswer() const {
    return graph().edgeCount();
}

int Mission1_1::numericStart(int answer) const {
    const int start = answer - 2;
    return start < 0 ? 0 : start;
}

int Mission1_1::numericCorrectIndex(int answer) const {
    return answer - numericStart(answer);
}

std::string Mission1_1::vertexLabel(int v) const {
    if (v < 0 || v >= graph().vertexCount()) {
        return "";
    }
    return graph().vertex(v).label;
}

std::string Mission1_1::questionPrompt() const {
    if (question <= 0) {
        return "How many streets touch district " + vertexLabel(topDegreeVertex());
    }
    if (question == 1) {
        return "Click a district next to " + vertexLabel(0);
    }
    if (question == 2) {
        int a = 0;
        int b = 0;
        streetPair(a, b);
        return "Is there a street between " + vertexLabel(a) + " and " +
               vertexLabel(b);
    }
    return "How many streets are in the edge list";
}

void Mission1_1::fillChoices(LevelView& out) const {
    out.choiceCount = 6;
    for (int i = 0; i < LevelView::MAX_CHOICES; ++i) {
        out.choices[i].text = "";
        out.choices[i].enabled = false;
    }
    if (question == 1) {
        return;
    }
    if (question == 2) {
        out.choices[0].text = "YES";
        out.choices[0].enabled = true;
        out.choices[1].text = "NO";
        out.choices[1].enabled = true;
        return;
    }
    const int answer = question == 0 ? degreeAnswer() : edgeAnswer();
    const int start = numericStart(answer);
    for (int i = 0; i < 6; ++i) {
        out.choices[i].text = std::to_string(start + i);
        out.choices[i].enabled = true;
    }
}

void Mission1_1::resetVertexStates() {
    for (int v = 0; v < graph().vertexCount(); ++v) {
        setVertexState(v, VisState::NORMAL);
    }
    rejectedVertex = -1;
}

void Mission1_1::markStreetFrontier() {
    int a = 0;
    int b = 0;
    streetPair(a, b);
    if (a >= 0 && a < graph().vertexCount()) {
        setVertexState(a, VisState::FRONTIER);
    }
    if (b >= 0 && b < graph().vertexCount()) {
        setVertexState(b, VisState::FRONTIER);
    }
}

void Mission1_1::clearStreetFrontier() {
    int a = 0;
    int b = 0;
    streetPair(a, b);
    if (a >= 0 && a < graph().vertexCount() &&
        vertexState(a) == VisState::FRONTIER) {
        setVertexState(a, VisState::NORMAL);
    }
    if (b >= 0 && b < graph().vertexCount() &&
        vertexState(b) == VisState::FRONTIER) {
        setVertexState(b, VisState::NORMAL);
    }
}

void Mission1_1::clearRejected() {
    if (rejectedVertex >= 0) {
        if (vertexState(rejectedVertex) == VisState::REJECTED) {
            setVertexState(rejectedVertex, VisState::NORMAL);
        }
        rejectedVertex = -1;
    }
}

void Mission1_1::markWrong() {
    addMistake();
    setMessage("Wrong answer, try again");
}
