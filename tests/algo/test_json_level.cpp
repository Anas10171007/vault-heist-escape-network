#include "../harness/TestRunner.h"
#include "util/Json.h"
#include "game/LevelManager.h"
#include "game/ScoreManager.h"

static bool contains(const std::string& s, const char* part) {
    return s.find(part) != std::string::npos;
}

static std::string replaceFirst(std::string t, const char* from, const char* to) {
    size_t p = t.find(from);
    if (p != std::string::npos) {
        t.replace(p, std::string(from).size(), to);
    }
    return t;
}

static void expectFail(TestRunner& r, JsonDoc* d, const char* name, const std::string& text, const char* msg, int pos) {
    bool ok = d->parse(text);
    r.checkBool("json", name, text.c_str(), false, ok);
    r.checkStr("json", name, "message", msg, d->error().c_str());
    if (pos >= 0) {
        r.checkInt("json", name, "position", pos, d->errorPos());
    }
}

static void jsonTests(TestRunner& r) {
    JsonDoc* d = new JsonDoc();
    bool ok = d->parse("{\"a\":1,\"b\":-2,\"s\":\"hi\",\"t\":true,\"f\":false,\"n\":null,\"arr\":[10,20,30],\"o\":{\"x\":7}}");
    r.checkBool("json", "parseOk", "mixed object", true, ok);
    int root = d->root();
    r.checkInt("json", "rootType", "object", JsonType::OBJECT, d->type(root));
    r.checkInt("json", "getInt", "a", 1, d->getInt(root, "a", 99));
    r.checkInt("json", "getNeg", "b", -2, d->getInt(root, "b", 99));
    r.checkInt("json", "getDefault", "missing", 99, d->getInt(root, "zzz", 99));
    r.checkStr("json", "getString", "s", "hi", d->getString(root, "s", "none").c_str());
    r.checkStr("json", "getStringDef", "missing", "none", d->getString(root, "zzz", "none").c_str());
    r.checkBool("json", "getTrue", "t", true, d->getBool(root, "t", false));
    r.checkBool("json", "getFalse", "f", false, d->getBool(root, "f", true));
    r.checkBool("json", "getBoolDef", "missing", true, d->getBool(root, "zzz", true));
    r.checkBool("json", "hasNull", "n", true, d->has(root, "n"));
    r.checkInt("json", "nullType", "n", JsonType::NULLV, d->type(d->find(root, "n")));
    r.checkBool("json", "hasMissing", "zzz", false, d->has(root, "zzz"));
    int arr = d->find(root, "arr");
    r.checkInt("json", "arrayCount", "arr", 3, d->arrayCount(arr));
    r.checkInt("json", "arrayAt", "arr[1]", 20, d->intValue(d->arrayAt(arr, 1)));
    r.checkInt("json", "arrayAtOut", "arr[5]", -1, d->arrayAt(arr, 5));
    r.checkInt("json", "nested", "o.x", 7, d->getInt(d->find(root, "o"), "x", 0));
    r.checkInt("json", "getIntOnArray", "arr.x", 5, d->getInt(arr, "x", 5));
    r.checkBool("json", "emptyObj", "{}", true, d->parse("{}"));
    r.checkInt("json", "emptyArr", "[]", 0, d->parse("[]") ? d->arrayCount(d->root()) : -1);
    r.checkBool("json", "negative", "-12", true, d->parse("-12"));
    r.checkInt("json", "negativeVal", "-12", -12, d->intValue(d->root()));
    r.checkBool("json", "escape", "a\\\"b", true, d->parse("\"a\\\"b\""));
    r.checkStr("json", "escapeVal", "a\\\"b", "a\"b", d->strValue(d->root()).c_str());
    r.checkBool("json", "bom", "BOM then object", true, d->parse("\xEF\xBB\xBF{\"a\":1}"));
    r.checkInt("json", "bomVal", "a", 1, d->getInt(d->root(), "a", 0));
    expectFail(r, d, "badValue", "{\"a\": }", "unexpected character", 6);
    expectFail(r, d, "unclosedArray", "[1, 2", "expected , or ]", 5);
    expectFail(r, d, "unclosedString", "{\"a\": \"abc", "unterminated string", 10);
    expectFail(r, d, "decimal", "[1.5]", "only integers are supported", 2);
    expectFail(r, d, "empty", "", "unexpected end of text", 0);
    expectFail(r, d, "extra", "1 2", "extra text after value", 2);
    expectFail(r, d, "trailingComma", "[1,]", "unexpected character", 3);
    expectFail(r, d, "missingColon", "{\"a\" 1}", "expected :", 5);
    expectFail(r, d, "trailingKey", "{\"a\":1,}", "expected a quoted key", 7);
    expectFail(r, d, "bigNumber", "1234567890", "number too large", -1);
    expectFail(r, d, "badLiteral", "tru", "bad literal", 0);
    std::string deep(40, '[');
    expectFail(r, d, "tooDeep", deep, "nesting too deep", -1);
    delete d;
}

static std::string goodLevel() {
    return "{\"levels\":[{\"act\":1,\"level\":1,\"title\":\"Map\",\"mission\":\"Read it\",\"scoreMode\":\"selection\",\"mistakeBudget\":3,\"stages\":[{\"prompt\":\"Degree of C\",\"graph\":{\"vertices\":[{\"label\":\"A\",\"x\":10,\"y\":10},{\"label\":\"B\",\"x\":20,\"y\":10},{\"label\":\"C\",\"x\":30,\"y\":10}],\"edges\":[{\"from\":0,\"to\":1,\"weight\":4},{\"from\":1,\"to\":2,\"weight\":-3,\"directed\":true}]},\"expected\":{\"value\":2,\"text\":\"two\",\"list\":[0,1]}}]}]}";
}

static void expectLevelFail(TestRunner& r, LevelDef* d, const char* name, const std::string& text, const char* part) {
    std::string msg;
    bool ok = LevelManager::loadFromText(text, 1, 1, *d, msg);
    r.checkBool("level", name, "load fails", false, ok);
    r.checkBool("level", name, part, true, contains(msg, part));
}

static void levelTests(TestRunner& r) {
    LevelDef* d = new LevelDef();
    std::string msg;
    bool ok = LevelManager::loadFromText(goodLevel(), 1, 1, *d, msg);
    r.checkBool("level", "loadOk", "good level", true, ok);
    r.checkStr("level", "title", "title", "Map", d->title.c_str());
    r.checkInt("level", "stageCount", "stages", 1, d->stageCount);
    r.checkInt("level", "vertexCount", "vertices", 3, d->stages[0].graph.vertexCount());
    r.checkInt("level", "edgeCount", "edges", 2, d->stages[0].graph.edgeCount());
    r.checkInt("level", "mode", "selection", ScoreMode::SELECTION, d->scoreMode);
    r.checkInt("level", "budget", "3", 3, d->mistakeBudget);
    r.checkInt("level", "penaltyDefault", "1", 1, d->mistakePenalty);
    r.checkInt("level", "weightDefault", "e0", 4, d->stages[0].graph.edge(0).weight);
    r.checkInt("level", "heatDefault", "e0 heat from weight 4", 4, d->stages[0].graph.edge(0).heat);
    r.checkInt("level", "heatNegative", "e1 heat from weight -3", 3, d->stages[0].graph.edge(1).heat);
    r.checkBool("level", "directed", "e1", true, d->stages[0].graph.edge(1).directed);
    r.checkBool("level", "undirectedDefault", "e0", false, d->stages[0].graph.edge(0).directed);
    r.checkInt("level", "sourceDefault", "none", -1, d->stages[0].source);
    r.checkInt("level", "expectedValue", "2", 2, d->stages[0].expectedValue);
    r.checkStr("level", "expectedText", "two", "two", d->stages[0].expectedText.c_str());
    r.checkInt("level", "listCount", "2", 2, d->stages[0].expectedListCount);
    r.checkInt("level", "listItem", "list[1]", 1, d->stages[0].expectedList[1]);
    r.checkInt("level", "selectionCapacity", "no capacity", 0, LevelManager::routeCapacity(*d));
    std::string route = replaceFirst(replaceFirst(goodLevel(), "selection", "route"), "\"value\":2", "\"value\":10");
    ok = LevelManager::loadFromText(route, 1, 1, *d, msg);
    r.checkBool("level", "routeOk", "route level", true, ok);
    r.checkInt("level", "routeCapacity", "ref 10", 17, LevelManager::routeCapacity(*d));
    ok = LevelManager::loadFromText(replaceFirst(goodLevel(), "\"act\":1,", "\"act\":1,\"zzz\":[1,2],"), 1, 1, *d, msg);
    r.checkBool("level", "unknownIgnored", "extra field", true, ok);
    r.checkBool("level", "describe", "mentions title", true, contains(LevelManager::describe(*d), "Map"));
    ok = LevelManager::loadFromText(goodLevel(), 2, 1, *d, msg);
    r.checkBool("level", "notFound", "act 2", false, ok);
    r.checkBool("level", "notFoundMsg", "message", true, contains(msg, "not found"));
    expectLevelFail(r, d, "badJson", "{", "json error");
    expectLevelFail(r, d, "noLevels", "{\"x\":1}", "missing levels array");
    expectLevelFail(r, d, "noTitle", replaceFirst(goodLevel(), "\"title\":\"Map\",", ""), "missing title");
    expectLevelFail(r, d, "badMode", replaceFirst(goodLevel(), "selection", "fast"), "scoreMode");
    expectLevelFail(r, d, "noStages", replaceFirst(goodLevel(), "\"stages\"", "\"stagez\""), "stages");
    expectLevelFail(r, d, "noGraph", replaceFirst(goodLevel(), "\"graph\"", "\"grapx\""), "missing graph");
    expectLevelFail(r, d, "badEdge", replaceFirst(goodLevel(), "\"to\":1", "\"to\":9"), "bad edge");
    expectLevelFail(r, d, "noExpected", replaceFirst(goodLevel(), "\"expected\"", "\"expectez\""), "missing expected");
    expectLevelFail(r, d, "badChar", replaceFirst(goodLevel(), "Degree of C", "Degree of C?"), "font cannot draw");
    expectLevelFail(r, d, "badSource", replaceFirst(goodLevel(), "\"prompt\"", "\"source\":9,\"prompt\""), "not a vertex");
    ok = LevelManager::load(1, 1, *d, msg);
    r.checkBool("level", "fileLoad", "data/levels/act1.json", true, ok);
    r.checkInt("level", "fileVertices", "5 vertices", 5, d->stages[0].graph.vertexCount());
    r.checkInt("level", "fileValue", "degree of C", 3, d->stages[0].expectedValue);
    r.checkInt("level", "fileList", "3 neighbours", 3, d->stages[0].expectedListCount);
    ok = LevelManager::load(9, 9, *d, msg);
    r.checkBool("level", "fileMissing", "act9", false, ok);
    r.checkBool("level", "fileMissingMsg", "message", true, contains(msg, "cannot open"));
    delete d;
}

void runJsonLevelTests(TestRunner& runner) {
    jsonTests(runner);
    levelTests(runner);
}