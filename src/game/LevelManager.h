#pragma once
#include <string>
#include "graph/Graph.h"

struct LevelLimits {
    static constexpr int MAX_STAGES = 4;
    static constexpr int MAX_LIST = 16;
};

struct StageDef {
    Graph graph;
    std::string prompt;
    int source;
    int target;
    int start;
    int expectedValue;
    std::string expectedText;
    int expectedList[LevelLimits::MAX_LIST];
    int expectedListCount;
};

struct LevelDef {
    int act;
    int level;
    std::string title;
    std::string mission;
    int scoreMode;
    int mistakeBudget;
    int mistakePenalty;
    int stageCount;
    StageDef stages[LevelLimits::MAX_STAGES];
};

struct LevelManager {
    static bool load(int act, int level, LevelDef& out, std::string& message);
    static bool loadFromText(const std::string& text, int act, int level, LevelDef& out, std::string& message);
    static bool isAllowedText(const std::string& s);
    static int routeCapacity(const LevelDef& d);
    static std::string describe(const LevelDef& d);
};