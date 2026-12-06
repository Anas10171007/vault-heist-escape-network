#pragma once
#include <string>

struct VisState {
    static constexpr int NORMAL = 0;
    static constexpr int CURRENT = 1;
    static constexpr int FRONTIER = 2;
    static constexpr int VISITED = 3;
    static constexpr int ACCEPTED = 4;
    static constexpr int REJECTED = 5;
};

struct MissionStatus {
    static constexpr int PLAYING = 0;
    static constexpr int SUCCESS = 1;
    static constexpr int FAILED = 2;
};

struct PanelSection {
    static constexpr int MAX_LINES = 24;
    std::string title;
    std::string lines[MAX_LINES];
    int lineCount;
    int highlightLine;
};

struct ChoiceButton {
    std::string text;
    bool enabled;
};

struct LevelView {
    static constexpr int MAX_V = 16;
    static constexpr int MAX_E = 32;
    static constexpr int MAX_SECTIONS = 4;
    static constexpr int MAX_CHOICES = 6;
    int vertexCount;
    int vx[MAX_V];
    int vy[MAX_V];
    int vstate[MAX_V];
    std::string vlabel[MAX_V];
    int edgeCount;
    int efrom[MAX_E];
    int eto[MAX_E];
    int eweight[MAX_E];
    int estate[MAX_E];
    bool edirected[MAX_E];
    int eoffset[MAX_E];
    bool eshowWeight[MAX_E];
    PanelSection sections[MAX_SECTIONS];
    int sectionCount;
    ChoiceButton choices[MAX_CHOICES];
    int choiceCount;
    std::string message;
    int heat;
    int capacity;
    int mistakes;
    int mistakeBudget;
    int status;
    int stars;
    std::string referenceAnswer;
    std::string explanation;
    std::string complexity;
    std::string title;
    std::string objective;
    void clear();
};

class Mission {
public:
    virtual ~Mission() {}
    virtual void onVertexClick(int v) = 0;
    virtual void onEdgeClick(int e) = 0;
    virtual void onChoice(int c) = 0;
    virtual void step() = 0;
    virtual void run() = 0;
    virtual void restart() = 0;
    virtual void view(LevelView& out) const = 0;
    virtual int status() const = 0;
    virtual std::string hint() {
        return "Step to see the next model move";
    }
};