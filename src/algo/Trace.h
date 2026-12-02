#pragma once
#include <string>

struct StepKind {
    static constexpr int INIT = 0;
    static constexpr int VISIT = 1;
    static constexpr int ENQUEUE = 2;
    static constexpr int DEQUEUE = 3;
    static constexpr int PUSH = 4;
    static constexpr int POP = 5;
    static constexpr int DISCOVER = 6;
    static constexpr int RELAX = 7;
    static constexpr int SETTLE = 8;
    static constexpr int EDGE_ACCEPT = 9;
    static constexpr int EDGE_REJECT = 10;
    static constexpr int UNION = 11;
    static constexpr int COLOR = 12;
    static constexpr int CONFLICT = 13;
    static constexpr int LOW_UPDATE = 14;
    static constexpr int AUGMENT = 15;
    static constexpr int FLOW_UPDATE = 16;
    static constexpr int CUT = 17;
    static constexpr int DONE = 18;
};

struct Step {
    int kind;
    int a;
    int b;
    int c;
    int d;
    std::string text;
};

class Trace {
public:
    static constexpr int MAX_STEPS = 2000;
    void append(int kind, int a, int b, int c, int d, const std::string& text);
    int size() const;
    const Step& at(int i) const;
    void clear();
    void setRecord(bool on);
    bool isRecording() const;
    bool overflowed() const;
private:
    Step steps[MAX_STEPS];
    int n = 0;
    bool record = true;
    bool over = false;
};