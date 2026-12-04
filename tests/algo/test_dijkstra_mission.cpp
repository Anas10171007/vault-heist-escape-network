#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "algo/Trace.h"
#include "game/LevelManager.h"
#include "game/MissionBase.h"
#include "graph/Graph.h"
#include "validate/Validator.h"

#include <cstdio>
#include <string>

struct MissionText {
    static std::string ints(const int* values, int count) {
        std::string out;
        char buffer[32];
        for (int i = 0; i < count; ++i) {
            if (i > 0) {
                out += ',';
            }
            std::snprintf(buffer, sizeof(buffer), "%d", values[i]);
            out += buffer;
        }
        return out;
    }
};

struct MissionGraphs {
    static void dijkstraG(Graph& g) {
        g.init();
        for (int i = 0; i < 5; ++i) {
            g.addVertex("V", i * 10, i * 10);
        }
        g.addEdge(0, 1, 4, 0, false, 0);
        g.addEdge(0, 2, 1, 0, false, 0);
        g.addEdge(2, 1, 2, 0, false, 0);
        g.addEdge(1, 3, 1, 0, false, 0);
        g.addEdge(2, 3, 5, 0, false, 0);
    }

    static void dijkstraZero(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i * 10, i * 10);
        }
        g.addEdge(0, 1, 0, 0, true, 0);
        g.addEdge(1, 2, 5, 0, true, 0);
        g.addEdge(0, 2, 5, 0, true, 0);
    }

    static void dijkstraNegative(Graph& g) {
        g.init();
        for (int i = 0; i < 3; ++i) {
            g.addVertex("V", i * 10, i * 10);
        }
        g.addEdge(0, 1, 2, 0, false, 0);
        g.addEdge(1, 2, -1, 0, false, 0);
    }

    static void dijkstraSingle(Graph& g) {
        g.init();
        g.addVertex("V", 0, 0);
    }

    static void dijkstraStar(Graph& g) {
        g.init();
        for (int i = 0; i < 4; ++i) {
            g.addVertex("V", i * 10, i * 10);
        }
        g.addEdge(0, 1, 1, 0, false, 0);
        g.addEdge(0, 2, 1, 0, false, 0);
        g.addEdge(0, 3, 1, 0, false, 0);
    }
};

struct MissionCheck {
    static void path(TestRunner& r, const char* name, const Graph& g,
                     int source, const PathResult& res, bool expected) {
        std::string message;
        const bool ok = Validator::checkShortestPath(g, source, res, message);
        r.checkBool("dijkstra", name, "validator", expected, ok);
    }
};

class TestMission : public MissionBase {
public:
    explicit TestMission(bool failValidationIn) : failValidation(failValidationIn) {
    }

    void causeMistake() {
        addMistake();
    }

protected:
    void buildStage(int stage) override {
        (void)stage;
        trace().append(StepKind::ENQUEUE, 0, 0, 0, 0, "step 0");
        trace().append(StepKind::DEQUEUE, 0, 0, 0, 0, "step 1");
        trace().append(StepKind::ENQUEUE, 1, 0, 0, 0, "step 2");
        trace().append(StepKind::EDGE_ACCEPT, 0, 0, 0, 0, "step 3");
        trace().append(StepKind::DONE, 0, 0, 0, 0, "step 4");
    }

    bool validateResult(std::string& message) override {
        if (failValidation) {
            message = "no";
            return false;
        }
        message = "ok";
        return true;
    }

private:
    bool failValidation;
};

static bool loadTestLevel(LevelDef& def, std::string& message) {
    const char* text =
        "{\"levels\":[{\"act\":1,\"level\":1,\"title\":\"Base\","
        "\"mission\":\"Walk it\",\"scoreMode\":\"selection\","
        "\"mistakeBudget\":2,\"stages\":[{\"prompt\":\"Trace walk\","
        "\"graph\":{\"vertices\":[{\"label\":\"A\",\"x\":10,\"y\":20},"
        "{\"label\":\"B\",\"x\":30,\"y\":20},{\"label\":\"C\",\"x\":50,\"y\":20}],"
        "\"edges\":[{\"from\":0,\"to\":1,\"weight\":1},"
        "{\"from\":1,\"to\":2,\"weight\":2}]},"
        "\"expected\":{\"value\":7,\"text\":\"done\",\"list\":[0,1,2]}}]}]}";
    return LevelManager::loadFromText(text, 1, 1, def, message);
}

static bool sameVertexStates(const LevelView& a, const LevelView& b) {
    if (a.vertexCount != b.vertexCount) {
        return false;
    }
    for (int i = 0; i < a.vertexCount; ++i) {
        if (a.vstate[i] != b.vstate[i]) {
            return false;
        }
    }
    return true;
}

static bool sameEdgeStates(const LevelView& a, const LevelView& b) {
    if (a.edgeCount != b.edgeCount) {
        return false;
    }
    for (int i = 0; i < a.edgeCount; ++i) {
        if (a.estate[i] != b.estate[i]) {
            return false;
        }
    }
    return true;
}

static void dijkstraTests(TestRunner& runner) {
    Trace* t = new Trace();
    {
        Graph g;
        MissionGraphs::dijkstraG(g);
        PathResult res;
        t->clear();
        const int err = Algo::dijkstra(g, 0, res, *t);
        runner.checkInt("dijkstra", "gError", "source 0", ErrorCode::OK, err);
        runner.checkStr("dijkstra", "gDistFirst", "v0..v3", "0,3,1,4",
                        MissionText::ints(res.dist, 4).c_str());
        runner.checkInt("dijkstra", "gDist4", "v4 isolated", Limits::INF, res.dist[4]);
        runner.checkInt("dijkstra", "gParent1", "v1", 2, res.parent[1]);
        runner.checkInt("dijkstra", "gParent2", "v2", 0, res.parent[2]);
        runner.checkInt("dijkstra", "gParent3", "v3", 1, res.parent[3]);
        runner.checkInt("dijkstra", "gParentEdge1", "v1", 2, res.parentEdge[1]);
        runner.checkInt("dijkstra", "gParentEdge2", "v2", 1, res.parentEdge[2]);
        runner.checkInt("dijkstra", "gParentEdge3", "v3", 3, res.parentEdge[3]);
        runner.checkInt("dijkstra", "gSettleCount", "reachable 4", 4, res.settleCount);
        runner.checkStr("dijkstra", "gSettleOrder", "from 0", "0,2,1,3",
                        MissionText::ints(res.settleOrder, res.settleCount).c_str());
        int path[Limits::MAX_V];
        const int pathLen = Algo::pathTo(res, 3, path);
        runner.checkInt("dijkstra", "gPathLen", "to 3", 4, pathLen);
        runner.checkStr("dijkstra", "gPath", "to 3", "0,2,1,3",
                        MissionText::ints(path, pathLen).c_str());
        runner.checkInt("dijkstra", "gUnreachable", "to 4", 0, Algo::pathTo(res, 4, path));
        int settleSteps = 0;
        for (int i = 0; i < t->size(); ++i) {
            if (t->at(i).kind == StepKind::SETTLE) {
                ++settleSteps;
            }
        }
        runner.checkInt("dijkstra", "gSettleSteps", "trace", 4, settleSteps);
        MissionCheck::path(runner, "gValid", g, 0, res, true);

        PathResult quiet;
        t->clear();
        t->setRecord(false);
        Algo::dijkstra(g, 0, quiet, *t);
        runner.checkStr("dijkstra", "quietDist", "record off", "0,3,1,4",
                        MissionText::ints(quiet.dist, 4).c_str());
        runner.checkInt("dijkstra", "quietSettleCount", "record off", 4,
                        quiet.settleCount);
        runner.checkInt("dijkstra", "quietTraceSize", "record off", 0, t->size());
        MissionCheck::path(runner, "quietValid", g, 0, quiet, true);
        t->setRecord(true);
    }
    {
        Graph g;
        MissionGraphs::dijkstraZero(g);
        PathResult res;
        t->clear();
        const int err = Algo::dijkstra(g, 0, res, *t);
        runner.checkInt("dijkstra", "zeroError", "source 0", ErrorCode::OK, err);
        runner.checkStr("dijkstra", "zeroDist", "0,0,5", "0,0,5",
                        MissionText::ints(res.dist, 3).c_str());
        runner.checkInt("dijkstra", "zeroParent2", "tie keeps first", 0, res.parent[2]);
        MissionCheck::path(runner, "zeroValid", g, 0, res, true);
    }
    {
        Graph g;
        MissionGraphs::dijkstraNegative(g);
        PathResult res;
        t->clear();
        const int err = Algo::dijkstra(g, 0, res, *t);
        runner.checkInt("dijkstra", "negativeError", "w -1", ErrorCode::ERR_NEGATIVE_WEIGHT,
                        err);
        runner.checkInt("dijkstra", "negativeDist0", "initialised", Limits::INF,
                        res.dist[0]);
        runner.checkInt("dijkstra", "negativeParent0", "initialised", -1, res.parent[0]);
        runner.checkInt("dijkstra", "negativeSettleCount", "initialised", 0,
                        res.settleCount);
        runner.checkBool("dijkstra", "negativeFlag", "initialised", false,
                         res.hasNegativeCycle);
        runner.checkInt("dijkstra", "negativeCycleVertex", "initialised", -1,
                        res.cycleVertex);
        runner.checkInt("dijkstra", "negativeTraceSize", "no INIT", 0, t->size());
        MissionCheck::path(runner, "negativeRejected", g, 0, res, false);
    }
    {
        Graph g;
        MissionGraphs::dijkstraG(g);
        PathResult res;
        t->clear();
        runner.checkInt("dijkstra", "badSourceNeg", "-1", ErrorCode::ERR_BAD_INPUT,
                        Algo::dijkstra(g, -1, res, *t));
        MissionCheck::path(runner, "badSourceNegRejected", g, -1, res, false);
        t->clear();
        runner.checkInt("dijkstra", "badSourceHigh", "9", ErrorCode::ERR_BAD_INPUT,
                        Algo::dijkstra(g, 9, res, *t));
        MissionCheck::path(runner, "badSourceHighRejected", g, 9, res, false);
    }
    {
        Graph g;
        MissionGraphs::dijkstraSingle(g);
        PathResult res;
        t->clear();
        Algo::dijkstra(g, 0, res, *t);
        runner.checkInt("dijkstra", "singleDist", "v0", 0, res.dist[0]);
        runner.checkInt("dijkstra", "singleSettleCount", "v0", 1, res.settleCount);
        runner.checkInt("dijkstra", "singleSettleOrder", "v0", 0, res.settleOrder[0]);
        MissionCheck::path(runner, "singleValid", g, 0, res, true);
    }
    {
        Graph g;
        MissionGraphs::dijkstraStar(g);
        PathResult res;
        t->clear();
        Algo::dijkstra(g, 0, res, *t);
        runner.checkStr("dijkstra", "starSettleOrder", "ties by id", "0,1,2,3",
                        MissionText::ints(res.settleOrder, res.settleCount).c_str());
        MissionCheck::path(runner, "starValid", g, 0, res, true);
    }
    {
        Graph g;
        MissionGraphs::dijkstraG(g);
        PathResult res;
        t->clear();
        Algo::dijkstra(g, 0, res, *t);
        res.dist[3] = 9;
        MissionCheck::path(runner, "rejectDist", g, 0, res, false);
    }
    delete t;
}

static void missionTests(TestRunner& runner) {
    LevelDef* def = new LevelDef();
    std::string message;
    const bool loaded = loadTestLevel(*def, message);
    runner.checkBool("mission", "loadLevel", "test level", true, loaded);
    TestMission* m = new TestMission(false);
    const bool inited = m->init(*def, message);
    runner.checkBool("mission", "init", "test mission", true, inited);
    LevelView* initial = new LevelView();
    m->view(*initial);
    runner.checkInt("mission", "vertexCount", "3", 3, initial->vertexCount);
    runner.checkInt("mission", "edgeCount", "2", 2, initial->edgeCount);
    runner.checkStr("mission", "title", "Base", "Base", initial->title.c_str());
    runner.checkStr("mission", "objective", "Trace walk", "Trace walk",
                    initial->objective.c_str());
    runner.checkInt("mission", "initialStatus", "playing", MissionStatus::PLAYING,
                    initial->status);
    runner.checkInt("mission", "initialHeat", "0", 0, initial->heat);
    runner.checkInt("mission", "initialCapacity", "selection", 0, initial->capacity);
    runner.checkInt("mission", "initialMistakes", "0", 0, initial->mistakes);
    runner.checkInt("mission", "mistakeBudget", "2", 2, initial->mistakeBudget);
    runner.checkInt("mission", "initialStars", "0", 0, initial->stars);
    runner.checkStr("mission", "initialReference", "empty", "",
                    initial->referenceAnswer.c_str());
    runner.checkStr("mission", "initialExplanation", "empty", "",
                    initial->explanation.c_str());
    runner.checkStr("mission", "initialMessage", "empty", "", initial->message.c_str());
    runner.checkInt("mission", "initialSections", "one", 1, initial->sectionCount);
    runner.checkStr("mission", "panelTitle", "STEP", "STEP",
                    initial->sections[0].title.c_str());
    runner.checkStr("mission", "panelLine", "step 0 of 5", "step 0 of 5",
                    initial->sections[0].lines[0].c_str());
    runner.checkInt("mission", "initialV0", "normal", VisState::NORMAL,
                    initial->vstate[0]);
    runner.checkInt("mission", "initialE0", "normal", VisState::NORMAL,
                    initial->estate[0]);
    bool initialVAllNormal = true;
    for (int i = 0; i < initial->vertexCount; ++i) {
        if (initial->vstate[i] != VisState::NORMAL) {
            initialVAllNormal = false;
        }
    }
    bool initialEAllNormal = true;
    for (int i = 0; i < initial->edgeCount; ++i) {
        if (initial->estate[i] != VisState::NORMAL) {
            initialEAllNormal = false;
        }
    }
    runner.checkBool("mission", "initialVAllNormal", "all vertices", true,
                     initialVAllNormal);
    runner.checkBool("mission", "initialEAllNormal", "all edges", true,
                     initialEAllNormal);
    runner.checkInt("mission", "traceSize", "5", 5, m->traceSize());
    runner.checkInt("mission", "stageIndex", "0", 0, m->stageIndex());
    runner.checkInt("mission", "stageCount", "1", 1, m->stageCount());

    m->step();
    LevelView* afterOne = new LevelView();
    m->view(*afterOne);
    runner.checkInt("mission", "afterOneV0", "frontier", VisState::FRONTIER,
                    afterOne->vstate[0]);
    runner.checkStr("mission", "afterOneMessage", "step text", "step 0",
                    afterOne->message.c_str());
    runner.checkStr("mission", "afterOnePanel", "step 1 of 5", "step 1 of 5",
                    afterOne->sections[0].lines[0].c_str());

    m->step();
    LevelView* afterTwo = new LevelView();
    m->view(*afterTwo);
    runner.checkInt("mission", "afterTwoV0", "visited", VisState::VISITED,
                    afterTwo->vstate[0]);
    runner.checkStr("mission", "afterTwoMessage", "step text", "step 1",
                    afterTwo->message.c_str());

    m->step();
    LevelView* afterThree = new LevelView();
    m->view(*afterThree);
    runner.checkInt("mission", "afterThreeV1", "frontier", VisState::FRONTIER,
                    afterThree->vstate[1]);

    m->step();
    LevelView* afterFour = new LevelView();
    m->view(*afterFour);
    runner.checkInt("mission", "afterFourE0", "accepted", VisState::ACCEPTED,
                    afterFour->estate[0]);

    m->step();
    LevelView* finalView = new LevelView();
    m->view(*finalView);
    runner.checkInt("mission", "finalStatus", "success", MissionStatus::SUCCESS,
                    finalView->status);
    runner.checkInt("mission", "finalStars", "3", 3, finalView->stars);
    runner.checkStr("mission", "finalReference", "last expected", "done",
                    finalView->referenceAnswer.c_str());
    runner.checkStr("mission", "finalExplanation", "default empty", "",
                    finalView->explanation.c_str());
    runner.checkStr("mission", "finalMessage", "validator ok", "ok",
                    finalView->message.c_str());
    runner.checkInt("mission", "finalStepIndex", "5", 5, m->stepIndex());

    m->step();
    LevelView* afterEnd = new LevelView();
    m->view(*afterEnd);
    runner.checkInt("mission", "afterEndStatus", "unchanged", MissionStatus::SUCCESS,
                    afterEnd->status);
    runner.checkInt("mission", "afterEndStepIndex", "unchanged", 5, m->stepIndex());
    runner.checkInt("mission", "afterEndStars", "unchanged", 3, afterEnd->stars);
    runner.checkBool("mission", "afterEndVStates", "unchanged", true,
                     sameVertexStates(*finalView, *afterEnd));
    runner.checkBool("mission", "afterEndEStates", "unchanged", true,
                     sameEdgeStates(*finalView, *afterEnd));
    runner.checkStr("mission", "afterEndMessage", "unchanged", "ok",
                    afterEnd->message.c_str());

    m->restart();
    LevelView* restarted = new LevelView();
    m->view(*restarted);
    runner.checkBool("mission", "restartVStates", "all normal", true,
                     sameVertexStates(*initial, *restarted));
    runner.checkBool("mission", "restartEStates", "all normal", true,
                     sameEdgeStates(*initial, *restarted));
    runner.checkInt("mission", "restartStatus", "playing", MissionStatus::PLAYING,
                    restarted->status);
    runner.checkInt("mission", "restartStars", "0", 0, restarted->stars);
    runner.checkInt("mission", "restartHeat", "0", 0, restarted->heat);
    runner.checkInt("mission", "restartMistakes", "0", 0, restarted->mistakes);
    runner.checkStr("mission", "restartMessage", "empty", "",
                    restarted->message.c_str());
    runner.checkInt("mission", "restartStepIndex", "0", 0, m->stepIndex());

    TestMission* runnerMission = new TestMission(false);
    runnerMission->init(*def, message);
    runnerMission->run();
    LevelView* runView = new LevelView();
    runnerMission->view(*runView);
    runner.checkBool("mission", "runVStates", "same as stepped", true,
                     sameVertexStates(*finalView, *runView));
    runner.checkBool("mission", "runEStates", "same as stepped", true,
                     sameEdgeStates(*finalView, *runView));
    runner.checkInt("mission", "runStatus", "success", MissionStatus::SUCCESS,
                    runView->status);
    runner.checkInt("mission", "runStars", "3", 3, runView->stars);

    TestMission* failedMission = new TestMission(false);
    failedMission->init(*def, message);
    failedMission->causeMistake();
    failedMission->causeMistake();
    LevelView* failedView = new LevelView();
    failedMission->view(*failedView);
    runner.checkInt("mission", "failedStatus", "budget reached", MissionStatus::FAILED,
                    failedView->status);
    runner.checkInt("mission", "failedStars", "0", 0, failedView->stars);
    runner.checkInt("mission", "failedMistakes", "2", 2, failedView->mistakes);
    runner.checkInt("mission", "failedStepIndex", "0", 0, failedMission->stepIndex());
    failedMission->step();
    failedMission->view(*failedView);
    runner.checkInt("mission", "failedStepStatus", "unchanged", MissionStatus::FAILED,
                    failedView->status);
    runner.checkInt("mission", "failedStepIndexAfter", "unchanged", 0,
                    failedMission->stepIndex());

    TestMission* invalidMission = new TestMission(true);
    invalidMission->init(*def, message);
    invalidMission->run();
    LevelView* invalidView = new LevelView();
    invalidMission->view(*invalidView);
    runner.checkInt("mission", "invalidStatus", "failed", MissionStatus::FAILED,
                    invalidView->status);
    runner.checkInt("mission", "invalidStars", "0", 0, invalidView->stars);
    runner.checkStr("mission", "invalidReference", "last expected", "done",
                    invalidView->referenceAnswer.c_str());
    runner.checkStr("mission", "invalidMessage", "validator no", "no",
                    invalidView->message.c_str());

    delete invalidView;
    delete invalidMission;
    delete failedView;
    delete failedMission;
    delete runView;
    delete runnerMission;
    delete restarted;
    delete afterEnd;
    delete finalView;
    delete afterFour;
    delete afterThree;
    delete afterTwo;
    delete afterOne;
    delete initial;
    delete m;
    delete def;
}

void runDijkstraMissionTests(TestRunner& runner) {
    dijkstraTests(runner);
    missionTests(runner);
}
