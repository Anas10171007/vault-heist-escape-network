#include "game/LevelManager.h"
#include "game/ScoreManager.h"
#include "util/Json.h"

static bool fail(std::string& m, const std::string& text) {
    m = text;
    return false;
}

static bool stageFail(std::string& m, int idx, const std::string& text) {
    m = "stage " + std::to_string(idx + 1) + ": " + text;
    return false;
}

bool LevelManager::isAllowedText(const std::string& s) {
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                  c == ' ' || c == '+' || c == '-' || c == ':' || c == '/' || c == '.' ||
                  c == ',' || c == '(' || c == ')' || c == '>';
        if (!ok) {
            return false;
        }
    }
    return true;
}

static bool readStage(const JsonDoc& d, int sg, int idx, StageDef& st, std::string& m) {
    st.prompt = d.getString(sg, "prompt", "");
    if (!LevelManager::isAllowedText(st.prompt)) {
        return stageFail(m, idx, "prompt has a character the font cannot draw");
    }
    st.source = d.getInt(sg, "source", -1);
    st.target = d.getInt(sg, "target", -1);
    st.start = d.getInt(sg, "start", -1);
    int g = d.find(sg, "graph");
    if (g < 0) {
        return stageFail(m, idx, "missing graph");
    }
    int vs = d.find(g, "vertices");
    int es = d.find(g, "edges");
    if (vs < 0 || d.type(vs) != JsonType::ARRAY) {
        return stageFail(m, idx, "graph needs a vertices array");
    }
    if (es < 0 || d.type(es) != JsonType::ARRAY) {
        return stageFail(m, idx, "graph needs an edges array");
    }
    st.graph.init();
    int vn = d.arrayCount(vs);
    for (int i = 0; i < vn; i++) {
        int v = d.arrayAt(vs, i);
        if (!d.has(v, "label") || !d.has(v, "x") || !d.has(v, "y")) {
            return stageFail(m, idx, "vertex " + std::to_string(i) + " needs label, x and y");
        }
        std::string label = d.getString(v, "label", "");
        if (!LevelManager::isAllowedText(label)) {
            return stageFail(m, idx, "vertex label has a character the font cannot draw");
        }
        if (st.graph.addVertex(label, d.getInt(v, "x", 0), d.getInt(v, "y", 0)) < 0) {
            return stageFail(m, idx, "too many vertices (max 16)");
        }
    }
    int en = d.arrayCount(es);
    for (int i = 0; i < en; i++) {
        int e = d.arrayAt(es, i);
        if (!d.has(e, "from") || !d.has(e, "to")) {
            return stageFail(m, idx, "edge " + std::to_string(i) + " needs from and to");
        }
        int w = d.getInt(e, "weight", 1);
        int heat = d.getInt(e, "heat", -1);
        if (heat < 0) {
            heat = w < 0 ? -w : w;
            if (heat < 1) {
                heat = 1;
            }
        }
        if (st.graph.addEdge(d.getInt(e, "from", -1), d.getInt(e, "to", -1), w, d.getInt(e, "capacity", 0), d.getBool(e, "directed", false), heat) < 0) {
            return stageFail(m, idx, "bad edge " + std::to_string(i) + " (bad vertex, self loop or more than 32 edges)");
        }
    }
    int vc = st.graph.vertexCount();
    if (st.source < -1 || st.source >= vc || st.target < -1 || st.target >= vc || st.start < -1 || st.start >= vc) {
        return stageFail(m, idx, "source, target or start is not a vertex");
    }
    int ex = d.find(sg, "expected");
    if (ex < 0) {
        return stageFail(m, idx, "missing expected");
    }
    st.expectedValue = d.getInt(ex, "value", 0);
    st.expectedText = d.getString(ex, "text", "");
    if (!LevelManager::isAllowedText(st.expectedText)) {
        return stageFail(m, idx, "expected text has a character the font cannot draw");
    }
    st.expectedListCount = 0;
    int li = d.find(ex, "list");
    if (li >= 0) {
        int c = d.arrayCount(li);
        if (d.type(li) != JsonType::ARRAY || c > LevelLimits::MAX_LIST) {
            return stageFail(m, idx, "expected list must be an array of at most 16 integers");
        }
        for (int i = 0; i < c; i++) {
            int x = d.arrayAt(li, i);
            if (d.type(x) != JsonType::INT) {
                return stageFail(m, idx, "expected list holds a non-integer");
            }
            st.expectedList[i] = d.intValue(x);
        }
        st.expectedListCount = c;
    }
    return true;
}

static bool readLevel(const JsonDoc& d, int lv, LevelDef& out, std::string& m) {
    out.act = d.getInt(lv, "act", -1);
    out.level = d.getInt(lv, "level", -1);
    if (!d.has(lv, "title")) {
        return fail(m, "level is missing title");
    }
    if (!d.has(lv, "mission")) {
        return fail(m, "level is missing mission");
    }
    out.title = d.getString(lv, "title", "");
    out.mission = d.getString(lv, "mission", "");
    if (!LevelManager::isAllowedText(out.title)) {
        return fail(m, "title has a character the font cannot draw");
    }
    if (!LevelManager::isAllowedText(out.mission)) {
        return fail(m, "mission has a character the font cannot draw");
    }
    std::string mode = d.getString(lv, "scoreMode", "");
    if (mode == "route") {
        out.scoreMode = ScoreMode::ROUTE;
    } else if (mode == "selection") {
        out.scoreMode = ScoreMode::SELECTION;
    } else {
        return fail(m, "scoreMode must be route or selection");
    }
    out.mistakeBudget = d.getInt(lv, "mistakeBudget", 3);
    out.mistakePenalty = d.getInt(lv, "mistakePenalty", 1);
    if (out.mistakeBudget < 1 || out.mistakePenalty < 0) {
        return fail(m, "mistakeBudget must be at least 1 and mistakePenalty at least 0");
    }
    int stages = d.find(lv, "stages");
    int sc = d.arrayCount(stages);
    if (stages < 0 || d.type(stages) != JsonType::ARRAY || sc < 1 || sc > LevelLimits::MAX_STAGES) {
        return fail(m, "level needs a stages array with 1 to 4 stages");
    }
    out.stageCount = sc;
    for (int i = 0; i < sc; i++) {
        if (!readStage(d, d.arrayAt(stages, i), i, out.stages[i], m)) {
            return false;
        }
    }
    return true;
}

bool LevelManager::loadFromText(const std::string& text, int act, int level, LevelDef& out, std::string& message) {
    JsonDoc* doc = new JsonDoc();
    bool ok = false;
    if (!doc->parse(text)) {
        message = "json error at " + std::to_string(doc->errorPos()) + ": " + doc->error();
    } else {
        int levels = doc->find(doc->root(), "levels");
        if (levels < 0 || doc->type(levels) != JsonType::ARRAY) {
            message = "missing levels array";
        } else {
            int found = -1;
            int n = doc->arrayCount(levels);
            for (int i = 0; i < n && found < 0; i++) {
                int lv = doc->arrayAt(levels, i);
                if (doc->getInt(lv, "act", -1) == act && doc->getInt(lv, "level", -1) == level) {
                    found = lv;
                }
            }
            if (found < 0) {
                message = "level " + std::to_string(act) + "." + std::to_string(level) + " not found";
            } else {
                ok = readLevel(*doc, found, out, message);
            }
        }
    }
    delete doc;
    return ok;
}

bool LevelManager::load(int act, int level, LevelDef& out, std::string& message) {
    std::string path = "data/levels/act" + std::to_string(act) + ".json";
    std::string text;
    if (!JsonDoc::loadFile(path.c_str(), text)) {
        message = "cannot open file " + path + " (run from the repo root)";
        return false;
    }
    return loadFromText(text, act, level, out, message);
}

int LevelManager::routeCapacity(const LevelDef& d) {
    if (d.scoreMode != ScoreMode::ROUTE || d.stageCount < 1) {
        return 0;
    }
    ScoreManager sm;
    sm.init(ScoreMode::ROUTE, d.stages[0].expectedValue, d.mistakeBudget, d.mistakePenalty);
    return sm.capacity();
}

std::string LevelManager::describe(const LevelDef& d) {
    std::string s = "Level " + std::to_string(d.act) + "." + std::to_string(d.level) + " " + d.title + "\n";
    s += "Mission: " + d.mission + "\n";
    s += d.scoreMode == ScoreMode::ROUTE ? "Mode: route\n" : "Mode: selection\n";
    s += "Mistake budget: " + std::to_string(d.mistakeBudget) + ", penalty: " + std::to_string(d.mistakePenalty) + "\n";
    for (int i = 0; i < d.stageCount; i++) {
        const StageDef& st = d.stages[i];
        s += "Stage " + std::to_string(i + 1) + ": " + st.prompt + "\n";
        for (int v = 0; v < st.graph.vertexCount(); v++) {
            const Vertex& vx = st.graph.vertex(v);
            s += "  v" + std::to_string(v) + " " + vx.label + " at " + std::to_string(vx.x) + "," + std::to_string(vx.y) + "\n";
        }
        for (int e = 0; e < st.graph.edgeCount(); e++) {
            const Edge& ed = st.graph.edge(e);
            s += "  e" + std::to_string(e) + ": " + std::to_string(ed.from) + (ed.directed ? ">" : "-") + std::to_string(ed.to);
            s += " w" + std::to_string(ed.weight) + " c" + std::to_string(ed.capacity) + " heat" + std::to_string(ed.heat) + "\n";
        }
        s += "  expected value: " + std::to_string(st.expectedValue) + ", text: " + st.expectedText + ", list:";
        for (int k = 0; k < st.expectedListCount; k++) {
            s += " " + std::to_string(st.expectedList[k]);
        }
        s += "\n";
    }
    if (d.scoreMode == ScoreMode::ROUTE) {
        s += "Heat capacity: " + std::to_string(routeCapacity(d)) + "\n";
    }
    return s;
}