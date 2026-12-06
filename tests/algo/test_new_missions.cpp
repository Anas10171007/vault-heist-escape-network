#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "game/LevelManager.h"
#include "game/MissionApi.h"
#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "game/missions/Mission2_2.h"
#include "game/missions/Mission4_1.h"
#include "game/missions/Mission4_2.h"
#include "validate/Validator.h"

#include <string>

static bool textHas(const std::string& text, const char* part) {
    return text.find(part) != std::string::npos;
}

static void stepAll(MissionBase* mission) {
    for (int i = 0; i < 120 && mission->status() == MissionStatus::PLAYING;
         ++i) {
        mission->step();
    }
}

static void checkLevelFile(TestRunner& runner, const char* suite, int act,
                           int level, int expectedValue0,
                           int expectedValue1) {
    std::string message;
    LevelDef def;
    const bool loaded = LevelManager::load(act, level, def, message);
    runner.checkBool(suite, "load", "level file", true, loaded);
    if (!loaded) {
        return;
    }
    runner.checkInt(suite, "stageCount", "two stages", 2, def.stageCount);
    runner.checkBool(suite, "levelText", "title and mission",
                     LevelManager::isAllowedText(def.title) &&
                         LevelManager::isAllowedText(def.mission),
                     true);
    bool textOk = true;
    bool canvasOk = true;
    for (int i = 0; i < def.stageCount; ++i) {
        const StageDef& stage = def.stages[i];
        if (!LevelManager::isAllowedText(stage.prompt) ||
            !LevelManager::isAllowedText(stage.expectedText)) {
            textOk = false;
        }
        for (int v = 0; v < stage.graph.vertexCount(); ++v) {
            const Vertex& vertex = stage.graph.vertex(v);
            if (vertex.x < 40 || vertex.x > 820 || vertex.y < 120 ||
                vertex.y > 640) {
                canvasOk = false;
            }
        }
    }
    runner.checkBool(suite, "stageText", "prompts and expected text", true,
                     textOk);
    runner.checkBool(suite, "canvasBounds", "x 40..820 y 120..640", true,
                     canvasOk);
    runner.checkInt(suite, "expected0", "stage 1 value", expectedValue0,
                    def.stages[0].expectedValue);
    runner.checkInt(suite, "expected1", "stage 2 value", expectedValue1,
                    def.stages[1].expectedValue);
}

static void runM22Tests(TestRunner& runner) {
    const char* suite = "mission22";
    std::string message;
    checkLevelFile(runner, suite, 2, 2, 5, 3);

    LevelDef def;
    LevelManager::load(2, 2, def, message);
    bool heatsExplicit = true;
    bool signedWeight = false;
    for (int i = 0; i < def.stages[0].graph.edgeCount(); ++i) {
        const Edge& edge = def.stages[0].graph.edge(i);
        if (edge.heat <= 0) {
            heatsExplicit = false;
        }
        if (edge.weight < 0) {
            signedWeight = true;
        }
    }
    runner.checkBool(suite, "explicitHeat", "non-negative heat", true,
                     heatsExplicit);
    runner.checkBool(suite, "signedWeight", "negative weight present", true,
                     signedWeight);
    runner.checkBool(suite, "heatDiffers", "heat not always abs weight", true,
                     def.stages[0].graph.edge(0).heat !=
                         def.stages[0].graph.edge(0).weight);

    MissionBase* mission = MissionFactory::create(2, 2, message);
    runner.checkBool(suite, "factoryCreate", "2.2", true, mission != nullptr);
    runner.checkStr(suite, "factoryMessage", "2.2", "ok", message.c_str());
    if (mission == nullptr) {
        return;
    }
    LevelView initial;
    mission->view(initial);
    runner.checkInt(suite, "initialStatus", "playing", MissionStatus::PLAYING,
                    initial.status);
    runner.checkInt(suite, "initialStars", "none", 0, initial.stars);
    runner.checkInt(suite, "initialMistakes", "none", 0, initial.mistakes);
    runner.checkInt(suite, "initialHeat", "none", 0, initial.heat);
    runner.checkInt(suite, "initialCapacity", "(3*5+1)/2+2", 10,
                    initial.capacity);
    runner.checkInt(suite, "stageCount", "two stages", 2,
                    mission->stageCount());
    runner.checkInt(suite, "sectionCount", "four panels", 4,
                    initial.sectionCount);
    runner.checkStr(suite, "distTitle", "panel 0", "DISTANCES",
                    initial.sections[0].title.c_str());
    runner.checkStr(suite, "passTitle", "panel 1", "PASS",
                    initial.sections[1].title.c_str());
    runner.checkStr(suite, "pathTitle", "panel 2", "PATH",
                    initial.sections[2].title.c_str());
    runner.checkStr(suite, "questionTitle", "panel 3", "QUESTION",
                    initial.sections[3].title.c_str());
    runner.checkStr(suite, "distA", "source", "A: > 0",
                    initial.sections[0].lines[0].c_str());
    runner.checkStr(suite, "distB", "unreached", "B: INF",
                    initial.sections[0].lines[1].c_str());
    runner.checkStr(suite, "passLine", "first pass", "Pass 1 of 5",
                    initial.sections[1].lines[0].c_str());
    runner.checkStr(suite, "pathEmpty", "no clicks", "none",
                    initial.sections[2].lines[0].c_str());
    runner.checkStr(suite, "questionLine", "stage one", "Q 1 of 2",
                    initial.sections[3].lines[0].c_str());
    runner.checkInt(suite, "questionHighlight", "prompt", 1,
                    initial.sections[3].highlightLine);
    runner.checkInt(suite, "choiceCount", "next pass", 1,
                    initial.choiceCount);
    runner.checkStr(suite, "choiceText", "next pass", "Next pass",
                    initial.choices[0].text.c_str());

    mission->onEdgeClick(2);
    LevelView wrong;
    mission->view(wrong);
    runner.checkInt(suite, "wrongMistakes", "edge from INF", 1,
                    wrong.mistakes);
    runner.checkInt(suite, "wrongHeat", "penalty", 1, wrong.heat);
    runner.checkStr(suite, "wrongMessage", "retry",
                    "Wrong: that edge does not relax now",
                    wrong.message.c_str());

    mission->restart();
    LevelView restarted;
    mission->view(restarted);
    runner.checkInt(suite, "restartMistakes", "none", 0, restarted.mistakes);
    runner.checkInt(suite, "restartHeat", "none", 0, restarted.heat);
    runner.checkStr(suite, "restartDistB", "infinite", "B: INF",
                    restarted.sections[0].lines[1].c_str());

    const int relaxOrder[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    for (int i = 0; i < 8; ++i) {
        mission->onEdgeClick(relaxOrder[i]);
    }
    LevelView relaxed;
    mission->view(relaxed);
    runner.checkStr(suite, "relaxedC", "four", "C: V 2",
                    relaxed.sections[0].lines[2].c_str());
    runner.checkStr(suite, "relaxedE", "one", "E: V 1",
                    relaxed.sections[0].lines[4].c_str());
    runner.checkStr(suite, "relaxedF", "four", "F: V 4",
                    relaxed.sections[0].lines[5].c_str());
    runner.checkInt(suite, "relaxedMistakes", "none", 0, relaxed.mistakes);
    for (int i = 0; i < 4; ++i) {
        mission->onChoice(0);
    }
    LevelView pathPhase;
    mission->view(pathPhase);
    runner.checkStr(suite, "pathQuestion", "phase two", "Q 1 of 2",
                    pathPhase.sections[3].lines[0].c_str());
    runner.checkInt(suite, "pathChoiceCount", "no choices", 0,
                    pathPhase.choiceCount);
    runner.checkStr(suite, "pathPassLine", "clamped", "Pass 5 of 5",
                    pathPhase.sections[1].lines[0].c_str());

    mission->onEdgeClick(0);
    mission->onEdgeClick(2);
    mission->onEdgeClick(5);
    mission->onEdgeClick(7);
    runner.checkInt(suite, "afterPathStage", "stage two", 1,
                    mission->stageIndex());
    LevelView stage2;
    mission->view(stage2);
    runner.checkStr(suite, "stage2Choice0", "reachable", "Reachable",
                    stage2.choices[0].text.c_str());
    runner.checkStr(suite, "stage2Choice1", "not reachable", "Not reachable",
                    stage2.choices[1].text.c_str());
    runner.checkInt(suite, "stage2Heat", "carried route heat", 5,
                    stage2.heat);
    runner.checkInt(suite, "stage2Mistakes", "none", 0, stage2.mistakes);

    mission->onChoice(1);
    LevelView wrongChoice;
    mission->view(wrongChoice);
    runner.checkInt(suite, "wrongChoiceMistakes", "one", 1,
                    wrongChoice.mistakes);
    runner.checkInt(suite, "wrongChoiceHeat", "penalty", 6,
                    wrongChoice.heat);
    mission->onChoice(0);
    mission->onVertexClick(0);
    LevelView wrongVertex;
    mission->view(wrongVertex);
    runner.checkInt(suite, "wrongVertexMistakes", "two", 2,
                    wrongVertex.mistakes);
    mission->onVertexClick(1);
    LevelView success;
    mission->view(success);
    runner.checkInt(suite, "finalStatus", "success", MissionStatus::SUCCESS,
                    success.status);
    runner.checkInt(suite, "finalStars", "two mistakes route", 1,
                    success.stars);
    runner.checkInt(suite, "finalMistakes", "two", 2, success.mistakes);
    runner.checkInt(suite, "finalHeat", "five plus two", 7, success.heat);
    runner.checkStr(suite, "finalReference", "witness count", "3",
                    success.referenceAnswer.c_str());
    runner.checkBool(suite, "finalExplanation", "non empty", true,
                     !success.explanation.empty());
    runner.checkStr(suite, "finalMessage", "ok", "ok",
                    success.message.c_str());
    delete mission;

    MissionBase* clean = MissionFactory::create(2, 2, message);
    const int cleanRelax[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    for (int i = 0; i < 8; ++i) {
        clean->onEdgeClick(cleanRelax[i]);
    }
    for (int i = 0; i < 4; ++i) {
        clean->onChoice(0);
    }
    clean->onEdgeClick(0);
    clean->onEdgeClick(2);
    clean->onEdgeClick(5);
    clean->onEdgeClick(7);
    clean->onChoice(0);
    clean->onVertexClick(2);
    LevelView cleanView;
    clean->view(cleanView);
    runner.checkInt(suite, "cleanStatus", "success", MissionStatus::SUCCESS,
                    cleanView.status);
    runner.checkInt(suite, "cleanStars", "no mistakes", 3, cleanView.stars);
    runner.checkInt(suite, "cleanHeat", "route heat", 5, cleanView.heat);
    delete clean;

    MissionBase* failed = MissionFactory::create(2, 2, message);
    for (int i = 0; i < 5; ++i) {
        failed->onEdgeClick(2);
    }
    LevelView failedView;
    failed->view(failedView);
    runner.checkInt(suite, "mistakesFive", "five", 5, failedView.mistakes);
    runner.checkInt(suite, "heatFive", "penalty each", 5, failedView.heat);
    runner.checkInt(suite, "statusFive", "still playing",
                    MissionStatus::PLAYING, failedView.status);
    for (int i = 0; i < 5; ++i) {
        failed->onEdgeClick(2);
    }
    LevelView heatFailed;
    failed->view(heatFailed);
    runner.checkInt(suite, "heatFailStatus", "heat reached capacity",
                    MissionStatus::FAILED, heatFailed.status);
    failed->restart();
    LevelView failRestart;
    failed->view(failRestart);
    runner.checkInt(suite, "failRestartStatus", "playing",
                    MissionStatus::PLAYING, failRestart.status);
    runner.checkInt(suite, "failRestartHeat", "none", 0, failRestart.heat);
    delete failed;

    MissionBase* stepped = MissionFactory::create(2, 2, message);
    stepAll(stepped);
    MissionBase* ran = MissionFactory::create(2, 2, message);
    ran->run();
    LevelView steppedView;
    LevelView ranView;
    stepped->view(steppedView);
    ran->view(ranView);
    runner.checkInt(suite, "runStepStatus", "same", steppedView.status,
                    ranView.status);
    runner.checkInt(suite, "runStepStars", "same", steppedView.stars,
                    ranView.stars);
    runner.checkInt(suite, "runStepHeat", "same", steppedView.heat,
                    ranView.heat);
    runner.checkInt(suite, "runStepMistakes", "same", steppedView.mistakes,
                    ranView.mistakes);
    runner.checkInt(suite, "steppedHeatValue", "route heat five", 5,
                    steppedView.heat);
    runner.checkInt(suite, "ranHeatValue", "route heat five", 5, ranView.heat);
    delete stepped;
    delete ran;

    LevelManager::load(2, 2, def, message);
    def.stages[0].expectedValue = 99;
    Mission2_2* bad = new Mission2_2();
    const bool badOk = bad->init(def, message);
    runner.checkBool(suite, "badReference", "expected 99", false, badOk);
    runner.checkBool(suite, "badReferenceMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete bad;

    LevelManager::load(2, 2, def, message);
    def.stages[1].expectedList[1] = 5;
    Mission2_2* badList = new Mission2_2();
    const bool badListOk = badList->init(def, message);
    runner.checkBool(suite, "badList", "mutated witness", false, badListOk);
    runner.checkBool(suite, "badListMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete badList;

    LevelManager::load(2, 2, def, message);
    Trace quiet;
    quiet.setRecord(false);
    PathResult model;
    Algo::bellmanFord(def.stages[0].graph, def.stages[0].source, model, quiet);
    std::string validatorMessage;
    runner.checkBool(suite, "modelPath", "validator ok", true,
                     Validator::checkShortestPath(def.stages[0].graph,
                                                  def.stages[0].source, model,
                                                  validatorMessage));
    PathResult badDist = model;
    badDist.dist[2] = 0;
    runner.checkBool(suite, "validatorBadDist", "bad dist", false,
                     Validator::checkShortestPath(def.stages[0].graph,
                                                  def.stages[0].source,
                                                  badDist, validatorMessage));
    PathResult badParent = model;
    badParent.parentEdge[2] = -1;
    runner.checkBool(suite, "validatorBadParent", "bad parent edge", false,
                     Validator::checkShortestPath(def.stages[0].graph,
                                                  def.stages[0].source,
                                                  badParent, validatorMessage));
}

static void runM41Tests(TestRunner& runner) {
    const char* suite = "mission41";
    std::string message;
    checkLevelFile(runner, suite, 4, 1, 6, 1);

    MissionBase* mission = MissionFactory::create(4, 1, message);
    runner.checkBool(suite, "factoryCreate", "4.1", true, mission != nullptr);
    runner.checkStr(suite, "factoryMessage", "4.1", "ok", message.c_str());
    if (mission == nullptr) {
        return;
    }
    LevelView initial;
    mission->view(initial);
    runner.checkInt(suite, "initialStatus", "playing", MissionStatus::PLAYING,
                    initial.status);
    runner.checkInt(suite, "initialStars", "none", 0, initial.stars);
    runner.checkInt(suite, "initialMistakes", "none", 0, initial.mistakes);
    runner.checkInt(suite, "initialHeat", "selection", 0, initial.heat);
    runner.checkInt(suite, "initialCapacity", "selection", 0,
                    initial.capacity);
    runner.checkInt(suite, "sectionCount", "four panels", 4,
                    initial.sectionCount);
    runner.checkStr(suite, "inDegreeTitle", "panel 0", "IN-DEGREE",
                    initial.sections[0].title.c_str());
    runner.checkStr(suite, "queueTitle", "panel 1", "QUEUE",
                    initial.sections[1].title.c_str());
    runner.checkStr(suite, "orderTitle", "panel 2", "ORDER",
                    initial.sections[2].title.c_str());
    runner.checkStr(suite, "questionTitle", "panel 3", "QUESTION",
                    initial.sections[3].title.c_str());
    runner.checkStr(suite, "inDegreeA", "zero", "A: 0",
                    initial.sections[0].lines[0].c_str());
    runner.checkStr(suite, "inDegreeB", "one", "B: 1",
                    initial.sections[0].lines[1].c_str());
    runner.checkStr(suite, "queueFirst", "A ready", "A",
                    initial.sections[1].lines[0].c_str());
    runner.checkStr(suite, "orderEmpty", "none", "none",
                    initial.sections[2].lines[0].c_str());
    runner.checkInt(suite, "choiceCount", "no choices", 0,
                    initial.choiceCount);

    mission->onVertexClick(3);
    LevelView wrong;
    mission->view(wrong);
    runner.checkInt(suite, "wrongMistakes", "D has in-degree 2", 1,
                    wrong.mistakes);
    runner.checkStr(suite, "wrongMessage", "retry",
                    "Wrong: in-degree is not 0", wrong.message.c_str());
    mission->restart();
    LevelView restarted;
    mission->view(restarted);
    runner.checkInt(suite, "restartMistakes", "none", 0, restarted.mistakes);
    runner.checkInt(suite, "restartStage", "first", 0, mission->stageIndex());

    const int order[6] = {0, 1, 2, 3, 4, 5};
    for (int i = 0; i < 5; ++i) {
        mission->onVertexClick(order[i]);
    }
    LevelView almost;
    mission->view(almost);
    runner.checkInt(suite, "fivePlacedStage", "still stage one", 0,
                    mission->stageIndex());
    runner.checkStr(suite, "fivePlacedOrder", "F fifth", "E",
                    almost.sections[2].lines[4].c_str());
    mission->onVertexClick(5);
    runner.checkInt(suite, "afterOrderStage", "stage two", 1,
                    mission->stageIndex());
    LevelView stage2;
    mission->view(stage2);
    runner.checkStr(suite, "stage2Queue", "only F", "F",
                    stage2.sections[1].lines[0].c_str());
    mission->onVertexClick(5);
    LevelView phaseChoice;
    mission->view(phaseChoice);
    runner.checkInt(suite, "choiceCount2", "two choices", 2,
                    phaseChoice.choiceCount);
    runner.checkStr(suite, "choice0", "impossible", "Impossible",
                    phaseChoice.choices[0].text.c_str());
    runner.checkStr(suite, "choice1", "keep going", "Keep going",
                    phaseChoice.choices[1].text.c_str());
    mission->onChoice(1);
    LevelView wrongChoice;
    mission->view(wrongChoice);
    runner.checkInt(suite, "wrongChoiceMistakes", "one", 1,
                    wrongChoice.mistakes);
    mission->onChoice(0);
    LevelView success;
    mission->view(success);
    runner.checkInt(suite, "finalStatus", "success", MissionStatus::SUCCESS,
                    success.status);
    runner.checkInt(suite, "finalStars", "one mistake", 2, success.stars);
    runner.checkStr(suite, "finalReference", "cycle placed count", "1",
                    success.referenceAnswer.c_str());
    runner.checkBool(suite, "finalExplanation", "non empty", true,
                     !success.explanation.empty());
    runner.checkStr(suite, "finalMessage", "ok", "ok",
                    success.message.c_str());
    delete mission;

    MissionBase* clean = MissionFactory::create(4, 1, message);
    for (int i = 0; i < 6; ++i) {
        clean->onVertexClick(order[i]);
    }
    clean->onVertexClick(5);
    clean->onChoice(0);
    LevelView cleanView;
    clean->view(cleanView);
    runner.checkInt(suite, "cleanStatus", "success", MissionStatus::SUCCESS,
                    cleanView.status);
    runner.checkInt(suite, "cleanStars", "no mistakes", 3, cleanView.stars);
    delete clean;

    MissionBase* failed = MissionFactory::create(4, 1, message);
    for (int i = 0; i < 4; ++i) {
        failed->onVertexClick(3);
    }
    LevelView failedView;
    failed->view(failedView);
    runner.checkInt(suite, "budgetMistakes", "four", 4, failedView.mistakes);
    runner.checkInt(suite, "budgetStatus", "failed", MissionStatus::FAILED,
                    failedView.status);
    failed->restart();
    LevelView failRestart;
    failed->view(failRestart);
    runner.checkInt(suite, "failRestartMistakes", "none", 0,
                    failRestart.mistakes);
    runner.checkInt(suite, "failRestartStatus", "playing",
                    MissionStatus::PLAYING, failRestart.status);
    delete failed;

    MissionBase* stepped = MissionFactory::create(4, 1, message);
    stepAll(stepped);
    MissionBase* ran = MissionFactory::create(4, 1, message);
    ran->run();
    LevelView steppedView;
    LevelView ranView;
    stepped->view(steppedView);
    ran->view(ranView);
    runner.checkInt(suite, "runStepStatus", "same", steppedView.status,
                    ranView.status);
    runner.checkInt(suite, "runStepStars", "same", steppedView.stars,
                    ranView.stars);
    runner.checkInt(suite, "runStepMistakes", "same", steppedView.mistakes,
                    ranView.mistakes);
    delete stepped;
    delete ran;

    LevelDef def;
    LevelManager::load(4, 1, def, message);
    def.stages[0].expectedValue = 99;
    Mission4_1* bad = new Mission4_1();
    const bool badOk = bad->init(def, message);
    runner.checkBool(suite, "badReference", "expected 99", false, badOk);
    runner.checkBool(suite, "badReferenceMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete bad;
    LevelManager::load(4, 1, def, message);
    def.stages[1].expectedList[0] = 5;
    Mission4_1* badList = new Mission4_1();
    const bool badListOk = badList->init(def, message);
    runner.checkBool(suite, "badList", "mutated leftover", false, badListOk);
    runner.checkBool(suite, "badListMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete badList;

    LevelManager::load(4, 1, def, message);
    Trace quiet;
    quiet.setRecord(false);
    TopoResult model;
    Algo::kahn(def.stages[0].graph, model, quiet);
    std::string validatorMessage;
    runner.checkBool(suite, "modelOrder", "validator ok", true,
                     Validator::checkTopo(def.stages[0].graph, model,
                                          validatorMessage));
    TopoResult badOrder = model;
    badOrder.order[5] = 0;
    runner.checkBool(suite, "validatorBadOrder", "repeated vertex", false,
                     Validator::checkTopo(def.stages[0].graph, badOrder,
                                          validatorMessage));
    TopoResult badLeftover = model;
    badLeftover.hasCycle = true;
    badLeftover.leftover[0] = 0;
    badLeftover.leftoverCount = 1;
    runner.checkBool(suite, "validatorBadLeftover", "wrong leftover", false,
                     Validator::checkTopo(def.stages[0].graph, badLeftover,
                                          validatorMessage));
}

static void runM42Tests(TestRunner& runner) {
    const char* suite = "mission42";
    std::string message;
    checkLevelFile(runner, suite, 4, 2, 6, 2);

    MissionBase* mission = MissionFactory::create(4, 2, message);
    runner.checkBool(suite, "factoryCreate", "4.2", true, mission != nullptr);
    runner.checkStr(suite, "factoryMessage", "4.2", "ok", message.c_str());
    if (mission == nullptr) {
        return;
    }
    LevelView initial;
    mission->view(initial);
    runner.checkInt(suite, "initialStatus", "playing", MissionStatus::PLAYING,
                    initial.status);
    runner.checkInt(suite, "initialStars", "none", 0, initial.stars);
    runner.checkInt(suite, "initialMistakes", "none", 0, initial.mistakes);
    runner.checkInt(suite, "initialHeat", "selection", 0, initial.heat);
    runner.checkInt(suite, "sectionCount", "four panels", 4,
                    initial.sectionCount);
    runner.checkStr(suite, "groupsTitle", "panel 0", "GROUPS",
                    initial.sections[0].title.c_str());
    runner.checkStr(suite, "frontierTitle", "panel 1", "FRONTIER",
                    initial.sections[1].title.c_str());
    runner.checkStr(suite, "conflictTitle", "panel 2", "CONFLICT",
                    initial.sections[2].title.c_str());
    runner.checkStr(suite, "questionTitle", "panel 3", "QUESTION",
                    initial.sections[3].title.c_str());
    runner.checkStr(suite, "groupA", "text tag", "A: none",
                    initial.sections[0].lines[0].c_str());
    runner.checkStr(suite, "conflictNone", "no conflict", "none",
                    initial.sections[2].lines[0].c_str());
    runner.checkInt(suite, "questionHighlight", "prompt", 1,
                    initial.sections[3].highlightLine);

    // A in A, C in B: 1st click on B soft-blocks A, 2nd click B also conflicts.
    mission->onVertexClick(0);
    mission->onVertexClick(2);
    mission->onVertexClick(2);
    mission->onVertexClick(1);
    LevelView soft;
    mission->view(soft);
    runner.checkInt(suite, "softMistakes", "none yet", 0, soft.mistakes);
    runner.checkStr(suite, "softGroupB", "still none", "B: none",
                    soft.sections[0].lines[1].c_str());
    mission->onVertexClick(1);
    LevelView wrong;
    mission->view(wrong);
    runner.checkInt(suite, "wrongMistakes", "same group edge", 1,
                    wrong.mistakes);
    runner.checkStr(suite, "wrongMessage", "retry", "Wrong: same group edge",
                    wrong.message.c_str());
    runner.checkStr(suite, "wrongGroupB", "reverted", "B: none",
                    wrong.sections[0].lines[1].c_str());
    mission->restart();
    LevelView restarted;
    mission->view(restarted);
    runner.checkInt(suite, "restartMistakes", "none", 0, restarted.mistakes);
    runner.checkStr(suite, "restartGroupA", "none", "A: none",
                    restarted.sections[0].lines[0].c_str());

    const int bVertices[3] = {1, 3, 5};
    for (int i = 0; i < 3; ++i) {
        mission->onVertexClick(bVertices[i]);
        mission->onVertexClick(bVertices[i]);
    }
    const int aVertices[3] = {0, 2, 4};
    for (int i = 0; i < 3; ++i) {
        mission->onVertexClick(aVertices[i]);
    }
    runner.checkInt(suite, "afterGroupsStage", "stage two", 1,
                    mission->stageIndex());
    LevelView stage2;
    mission->view(stage2);
    runner.checkInt(suite, "stage2ChoiceCount", "no choices yet", 0,
                    stage2.choiceCount);
    mission->onEdgeClick(0);
    LevelView wrongEdge;
    mission->view(wrongEdge);
    runner.checkInt(suite, "wrongEdgeMistakes", "one", 1,
                    wrongEdge.mistakes);
    mission->onEdgeClick(2);
    LevelView conflict;
    mission->view(conflict);
    runner.checkInt(suite, "phaseChoiceCount", "two choices", 2,
                    conflict.choiceCount);
    runner.checkStr(suite, "stage2Choice0", "bipartite", "Bipartite",
                    conflict.choices[0].text.c_str());
    runner.checkStr(suite, "stage2Choice1", "not bipartite", "Not bipartite",
                    conflict.choices[1].text.c_str());
    runner.checkStr(suite, "conflictEdgeName", "C-D", "C-D",
                    conflict.sections[2].lines[0].c_str());
    mission->onChoice(0);
    LevelView wrongChoice;
    mission->view(wrongChoice);
    runner.checkInt(suite, "wrongChoiceMistakes", "two", 2,
                    wrongChoice.mistakes);
    mission->onChoice(1);
    LevelView success;
    mission->view(success);
    runner.checkInt(suite, "finalStatus", "success", MissionStatus::SUCCESS,
                    success.status);
    runner.checkInt(suite, "finalStars", "two mistakes", 1, success.stars);
    runner.checkStr(suite, "finalReference", "conflict edge", "2",
                    success.referenceAnswer.c_str());
    runner.checkBool(suite, "finalExplanation", "non empty", true,
                     !success.explanation.empty());
    runner.checkStr(suite, "finalMessage", "ok", "ok",
                    success.message.c_str());
    delete mission;

    MissionBase* clean = MissionFactory::create(4, 2, message);
    for (int i = 0; i < 3; ++i) {
        clean->onVertexClick(bVertices[i]);
        clean->onVertexClick(bVertices[i]);
    }
    for (int i = 0; i < 3; ++i) {
        clean->onVertexClick(aVertices[i]);
    }
    clean->onEdgeClick(2);
    clean->onChoice(1);
    LevelView cleanView;
    clean->view(cleanView);
    runner.checkInt(suite, "cleanStatus", "success", MissionStatus::SUCCESS,
                    cleanView.status);
    runner.checkInt(suite, "cleanStars", "no mistakes", 3, cleanView.stars);
    delete clean;

    MissionBase* failed = MissionFactory::create(4, 2, message);
    // Burn the budget on wrong stage-2 edges after a clean colouring.
    for (int i = 0; i < 3; ++i) {
        failed->onVertexClick(bVertices[i]);
        failed->onVertexClick(bVertices[i]);
    }
    for (int i = 0; i < 3; ++i) {
        failed->onVertexClick(aVertices[i]);
    }
    for (int i = 0; i < 4; ++i) {
        failed->onEdgeClick(0);
    }
    LevelView failedView;
    failed->view(failedView);
    runner.checkInt(suite, "budgetMistakes", "four", 4, failedView.mistakes);
    runner.checkInt(suite, "budgetStatus", "failed", MissionStatus::FAILED,
                    failedView.status);
    failed->restart();
    LevelView failRestart;
    failed->view(failRestart);
    runner.checkInt(suite, "failRestartMistakes", "none", 0,
                    failRestart.mistakes);
    runner.checkInt(suite, "failRestartStatus", "playing",
                    MissionStatus::PLAYING, failRestart.status);
    delete failed;

    MissionBase* stepped = MissionFactory::create(4, 2, message);
    stepAll(stepped);
    MissionBase* ran = MissionFactory::create(4, 2, message);
    ran->run();
    LevelView steppedView;
    LevelView ranView;
    stepped->view(steppedView);
    ran->view(ranView);
    runner.checkInt(suite, "runStepStatus", "same", steppedView.status,
                    ranView.status);
    runner.checkInt(suite, "runStepStars", "same", steppedView.stars,
                    ranView.stars);
    runner.checkInt(suite, "runStepMistakes", "same", steppedView.mistakes,
                    ranView.mistakes);
    runner.checkInt(suite, "stepSuccess", "guided step succeeds",
                    MissionStatus::SUCCESS, steppedView.status);
    runner.checkInt(suite, "stepStars", "no mistakes", 3, steppedView.stars);
    runner.checkInt(suite, "stepMistakes", "none", 0, steppedView.mistakes);
    runner.checkInt(suite, "runSuccess", "guided run succeeds",
                    MissionStatus::SUCCESS, ranView.status);
    runner.checkInt(suite, "runMistakes", "none", 0, ranView.mistakes);
    delete stepped;
    delete ran;

    // Partial group-A colouring then Run must not fail (old cycle Step did).
    MissionBase* partial = MissionFactory::create(4, 2, message);
    partial->onVertexClick(0);
    partial->onVertexClick(2);
    partial->onVertexClick(4);
    LevelView mid;
    partial->view(mid);
    runner.checkInt(suite, "partialMistakes", "none", 0, mid.mistakes);
    runner.checkStr(suite, "partialGroupA", "A", "A: A",
                    mid.sections[0].lines[0].c_str());
    runner.checkStr(suite, "partialGroupC", "A", "C: A",
                    mid.sections[0].lines[2].c_str());
    partial->run();
    LevelView partialDone;
    partial->view(partialDone);
    runner.checkInt(suite, "partialRunStatus", "success",
                    MissionStatus::SUCCESS, partialDone.status);
    runner.checkInt(suite, "partialRunMistakes", "none", 0,
                    partialDone.mistakes);
    runner.checkInt(suite, "partialRunStars", "three", 3, partialDone.stars);
    delete partial;

    // After A-side is coloured: 1st click blocks A, 2nd click lands on B.
    MissionBase* twoClick = MissionFactory::create(4, 2, message);
    twoClick->onVertexClick(0);
    twoClick->onVertexClick(2);
    twoClick->onVertexClick(4);
    twoClick->onVertexClick(1);
    LevelView oneClick;
    twoClick->view(oneClick);
    runner.checkInt(suite, "oneClickMistakes", "none", 0, oneClick.mistakes);
    runner.checkStr(suite, "oneClickGroupB", "still none", "B: none",
                    oneClick.sections[0].lines[1].c_str());
    twoClick->onVertexClick(1);
    LevelView twoClickView;
    twoClick->view(twoClickView);
    runner.checkInt(suite, "twoClickMistakes", "none", 0, twoClickView.mistakes);
    runner.checkStr(suite, "twoClickGroupB", "B", "B: B",
                    twoClickView.sections[0].lines[1].c_str());
    delete twoClick;

    LevelDef def;
    LevelManager::load(4, 2, def, message);
    def.stages[0].expectedValue = 99;
    Mission4_2* bad = new Mission4_2();
    const bool badOk = bad->init(def, message);
    runner.checkBool(suite, "badReference", "expected 99", false, badOk);
    runner.checkBool(suite, "badReferenceMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete bad;
    LevelManager::load(4, 2, def, message);
    def.stages[1].expectedList[0] = 4;
    Mission4_2* badList = new Mission4_2();
    const bool badListOk = badList->init(def, message);
    runner.checkBool(suite, "badList", "mutated odd cycle", false, badListOk);
    runner.checkBool(suite, "badListMessage", "reference mismatch", true,
                     textHas(message, "reference mismatch"));
    delete badList;

    LevelManager::load(4, 2, def, message);
    Trace quiet;
    quiet.setRecord(false);
    BipartiteResult model;
    Algo::bipartite(def.stages[0].graph, model, quiet);
    std::string validatorMessage;
    runner.checkBool(suite, "modelColors", "validator ok", true,
                     Validator::checkBipartite(def.stages[0].graph, model,
                                               validatorMessage));
    BipartiteResult badColors = model;
    badColors.color[1] = model.color[0];
    runner.checkBool(suite, "validatorBadColors", "same colour edge", false,
                     Validator::checkBipartite(def.stages[0].graph, badColors,
                                               validatorMessage));
    BipartiteResult odd;
    Algo::bipartite(def.stages[1].graph, odd, quiet);
    runner.checkBool(suite, "modelOdd", "validator ok", true,
                     Validator::checkBipartite(def.stages[1].graph, odd,
                                               validatorMessage));
    BipartiteResult badOdd = odd;
    badOdd.oddCycleLen = 4;
    runner.checkBool(suite, "validatorBadOdd", "even cycle", false,
                     Validator::checkBipartite(def.stages[1].graph, badOdd,
                                               validatorMessage));
}

void runNewMissionTests(TestRunner& runner) {
    runM22Tests(runner);
    runM41Tests(runner);
    runM42Tests(runner);
}
