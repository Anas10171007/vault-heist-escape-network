#include "algo/Trace.h"

void Trace::append(int kind, int a, int b, int c, int d, const std::string& text) {
    if (!record) {
        return;
    }
    if (n >= MAX_STEPS) {
        over = true;
        return;
    }
    steps[n].kind = kind;
    steps[n].a = a;
    steps[n].b = b;
    steps[n].c = c;
    steps[n].d = d;
    steps[n].text = text;
    n++;
}

int Trace::size() const {
    return n;
}

const Step& Trace::at(int i) const {
    return steps[i];
}

void Trace::clear() {
    n = 0;
    over = false;
}

void Trace::setRecord(bool on) {
    record = on;
}

bool Trace::isRecording() const {
    return record;
}

bool Trace::overflowed() const {
    return over;
}