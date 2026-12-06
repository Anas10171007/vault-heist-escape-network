#include "../harness/TestRunner.h"
#include "tests.h"

#include "algo/AlgoApi.h"
#include "game/LevelManager.h"
#include "game/MissionApi.h"
#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "game/missions/Mission1_2.h"
#include "game/missions/Mission2_1.h"
#include "validate/Validator.h"

#include <string>

static bool textHas(const std::string& text, const char* part) {
    return text.find(part) != std::string::npos;
}

static bool inCanvas(const LevelView& view) {
    for (int i = 0; i < view.vertexCount; ++i) {
        if (view.vx[i] < 40 || view.vx[i] > 820 ||
            view.vy[i] < 120 || view.vy[i] > 640) {
            return false;
        }
    }
    return true;
}

static void clickVertices(MissionBase* mission, const int* ids, int count) {
    for (int i = 0; i < count; ++i) {
        mission->onVertexClick(ids[i]);
    }
}

static void stepAll(MissionBase* mission) {
    for (int i = 0; i < 40 && mission->status() == MissionStatus::PLAYING; ++i) {
        mission->step();
    }
}

static void run2_1Tests(TestRunner& runner) {
    std::string message;
    MissionBase* route = MissionFactory::create(2, 1, message);
    runner.checkBool("mission21", "factoryCreate", "2.1", true,
                     route != nullptr);
    runner.checkStr("mission21", "factoryMessage", "2.1", "ok",
                    message.c_str());
    if (route == nullptr) {
        return;
    }

    LevelView initial;
    route->view(initial);
    runner.checkInt("mission21", "initialStatus", "playing",
                    MissionStatus::PLAYING, initial.status);
    runner.checkInt("mission21", "initialStars", "none", 0, initial.stars);
    runner.checkInt("mission21", "initialHeat", "route", 0, initial.heat);
    runner.checkInt("mission21", "initialCapacity", "(3*20+1)/2+2", 32,
                    initial.capacity);
    runner.checkInt("mission21", "initialMistakes", "none", 0,
                    initial.mistakes);
    runner.checkInt("mission21", "mistakeBudget", "level file", 4,
                    initial.mistakeBudget);
    runner.checkInt("mission21", "vertexCount", "A-F", 6, initial.vertexCount);
    runner.checkInt("mission21", "edgeCount", "nine edges", 9,
                    initial.edgeCount);
    runner.checkStr("mission21", "initialReference", "empty", "",
                    initial.referenceAnswer.c_str());
    runner.checkInt("mission21", "sectionCount", "four panels", 4,
                    initial.sectionCount);
    runner.checkStr("mission21", "distTitle", "panel 0", "DISTANCES",
                    initial.sections[0].title.c_str());
    runner.checkStr("mission21", "queueTitle", "panel 1", "QUEUE",
                    initial.sections[1].title.c_str());
    runner.checkStr("mission21", "pathTitle", "panel 2", "PATH",
                    initial.sections[2].title.c_str());
    runner.checkStr("mission21", "questionTitle", "panel 3", "QUESTION",
                    initial.sections[3].title.c_str());
    runner.checkStr("mission21", "distA", "source zero", "A: 0",
                    initial.sections[0].lines[0].c_str());
    runner.checkStr("mission21", "distB", "unreached", "B: INF",
                    initial.sections[0].lines[1].c_str());
    runner.checkStr("mission21", "distE", "unreached", "E: INF",
                    initial.sections[0].lines[4].c_str());
    runner.checkStr("mission21", "distF", "unreached", "F: INF",
                    initial.sections[0].lines[5].c_str());
    runner.checkStr("mission21", "queueEmpty", "no settles", "none",
                    initial.sections[1].lines[0].c_str());
    runner.checkStr("mission21", "pathEmpty", "no clicks", "none",
                    initial.sections[2].lines[0].c_str());
    runner.checkStr("mission21", "questionLine", "first", "Q 1 of 2",
                    initial.sections[3].lines[0].c_str());
    runner.checkStr("mission21", "questionPrompt", "settle",
                    "Click the next vertex to settle",
                    initial.sections[3].lines[1].c_str());
    runner.checkInt("mission21", "questionHighlight", "prompt", 1,
                    initial.sections[3].highlightLine);
    runner.checkInt("mission21", "sourceState", "source current",
                    VisState::CURRENT, initial.vstate[0]);
    runner.checkInt("mission21", "vertexBState", "normal", VisState::NORMAL,
                    initial.vstate[1]);
    runner.checkInt("mission21", "vertexEState", "normal", VisState::NORMAL,
                    initial.vstate[4]);
    bool edgesNormal = true;
    for (int i = 0; i < initial.edgeCount; ++i) {
        if (initial.estate[i] != VisState::NORMAL) {
            edgesNormal = false;
        }
    }
    runner.checkBool("mission21", "initialEdgesNormal", "all edges", true,
                     edgesNormal);
    runner.checkStr("mission21", "title", "level file", "Find the Route",
                    initial.title.c_str());
    runner.checkStr("mission21", "objective", "prompt",
                    "Click the next vertex to settle", initial.objective.c_str());
    runner.checkBool("mission21", "canvasBounds", "x 40..820 y 120..640", true,
                     inCanvas(initial));

    const int weights[9] = {7, 9, 14, 10, 15, 11, 2, 6, 9};
    for (int i = 0; i < 9; ++i) {
        const char* name = i == 0 ? "w0" : i == 1 ? "w1" : i == 2 ? "w2"
                         : i == 3 ? "w3" : i == 4 ? "w4" : i == 5 ? "w5"
                         : i == 6 ? "w6" : i == 7 ? "w7" : "w8";
        runner.checkInt("mission21", name, "edge weight", weights[i],
                        route->graph().edge(i).weight);
    }

    route->onVertexClick(1);
    LevelView wrongFirst;
    route->view(wrongFirst);
    runner.checkInt("mission21", "wrongFirstMistakes", "B before A", 1,
                    wrongFirst.mistakes);
    runner.checkInt("mission21", "wrongFirstHeat", "penalty one", 1,
                    wrongFirst.heat);
    runner.checkInt("mission21", "wrongFirstStatus", "playing",
                    MissionStatus::PLAYING, wrongFirst.status);
    runner.checkInt("mission21", "wrongFirstSource", "still current",
                    VisState::CURRENT, wrongFirst.vstate[0]);
    runner.checkStr("mission21", "wrongFirstMessage", "retry",
                    "Wrong: settle the cheapest tentative vertex",
                    wrongFirst.message.c_str());

    route->restart();
    LevelView restarted;
    route->view(restarted);
    runner.checkInt("mission21", "restartStatus", "playing",
                    MissionStatus::PLAYING, restarted.status);
    runner.checkInt("mission21", "restartMistakes", "none", 0,
                    restarted.mistakes);
    runner.checkInt("mission21", "restartHeat", "none", 0, restarted.heat);
    runner.checkInt("mission21", "restartSource", "current",
                    VisState::CURRENT, restarted.vstate[0]);
    runner.checkStr("mission21", "restartDistB", "infinite", "B: INF",
                    restarted.sections[0].lines[1].c_str());
    runner.checkStr("mission21", "restartQuestion", "first", "Q 1 of 2",
                    restarted.sections[3].lines[0].c_str());
    delete route;

    MissionBase* cAfterA = MissionFactory::create(2, 1, message);
    cAfterA->onVertexClick(0);
    cAfterA->onVertexClick(2);
    LevelView cAfterAView;
    cAfterA->view(cAfterAView);
    runner.checkInt("mission21", "cAfterAMistakes", "C nine is not minimum", 1,
                    cAfterAView.mistakes);
    runner.checkInt("mission21", "cAfterAHeat", "one penalty", 1,
                    cAfterAView.heat);
    runner.checkInt("mission21", "cAfterAStatus", "playing",
                    MissionStatus::PLAYING, cAfterAView.status);
    delete cAfterA;

    MissionBase* hand = MissionFactory::create(2, 1, message);
    hand->onVertexClick(0);
    LevelView afterA;
    hand->view(afterA);
    runner.checkInt("mission21", "afterAState", "visited", VisState::VISITED,
                    afterA.vstate[0]);
    runner.checkInt("mission21", "afterBFrontier", "relaxed seven",
                    VisState::FRONTIER, afterA.vstate[1]);
    runner.checkInt("mission21", "afterCFrontier", "relaxed nine",
                    VisState::FRONTIER, afterA.vstate[2]);
    runner.checkInt("mission21", "afterFFrontier", "relaxed fourteen",
                    VisState::FRONTIER, afterA.vstate[5]);
    runner.checkStr("mission21", "afterADistA", "settled", "A: 0V",
                    afterA.sections[0].lines[0].c_str());
    runner.checkStr("mission21", "afterADistB", "seven", "B: 7",
                    afterA.sections[0].lines[1].c_str());
    runner.checkStr("mission21", "afterADistC", "nine", "C: 9",
                    afterA.sections[0].lines[2].c_str());
    runner.checkStr("mission21", "afterADistF", "fourteen", "F: 14",
                    afterA.sections[0].lines[5].c_str());
    runner.checkStr("mission21", "afterADistE", "still infinite", "E: INF",
                    afterA.sections[0].lines[4].c_str());
    runner.checkStr("mission21", "afterAQueue", "A settled", "A",
                    afterA.sections[1].lines[0].c_str());
    runner.checkInt("mission21", "afterAMistakes", "correct", 0,
                    afterA.mistakes);

    hand->onVertexClick(1);
    LevelView afterB;
    hand->view(afterB);
    runner.checkInt("mission21", "afterBState", "visited", VisState::VISITED,
                    afterB.vstate[1]);
    runner.checkStr("mission21", "afterBDistD", "B plus B-D", "D: 22",
                    afterB.sections[0].lines[3].c_str());
    runner.checkStr("mission21", "afterBQueue", "second", "B",
                    afterB.sections[1].lines[1].c_str());

    hand->onVertexClick(2);
    LevelView afterC;
    hand->view(afterC);
    runner.checkInt("mission21", "afterCState", "visited", VisState::VISITED,
                    afterC.vstate[2]);
    runner.checkStr("mission21", "afterCDistD", "C plus C-D", "D: 20",
                    afterC.sections[0].lines[3].c_str());
    runner.checkStr("mission21", "afterCDistF", "C plus C-F", "F: 11",
                    afterC.sections[0].lines[5].c_str());
    runner.checkStr("mission21", "afterCQueue", "third", "C",
                    afterC.sections[1].lines[2].c_str());

    hand->onVertexClick(5);
    LevelView afterF;
    hand->view(afterF);
    runner.checkInt("mission21", "afterFState", "visited", VisState::VISITED,
                    afterF.vstate[5]);
    runner.checkStr("mission21", "afterFDistE", "F plus F-E", "E: 20",
                    afterF.sections[0].lines[4].c_str());
    runner.checkInt("mission21", "afterEFrontier", "relaxed twenty",
                    VisState::FRONTIER, afterF.vstate[4]);
    runner.checkStr("mission21", "afterFQueue", "fourth", "F",
                    afterF.sections[1].lines[3].c_str());

    hand->onVertexClick(2);
    LevelView wrongC;
    hand->view(wrongC);
    runner.checkInt("mission21", "wrongCMistakes", "C already settled", 1,
                    wrongC.mistakes);
    runner.checkInt("mission21", "wrongCHeat", "one penalty", 1, wrongC.heat);

    hand->onVertexClick(3);
    LevelView afterD;
    hand->view(afterD);
    runner.checkInt("mission21", "afterDState", "visited", VisState::VISITED,
                    afterD.vstate[3]);
    runner.checkStr("mission21", "afterDQuestion", "still settling E",
                    "Q 1 of 2", afterD.sections[3].lines[0].c_str());
    runner.checkInt("mission21", "afterDStatus", "playing",
                    MissionStatus::PLAYING, afterD.status);

    hand->onVertexClick(4);
    LevelView afterE;
    hand->view(afterE);
    runner.checkInt("mission21", "afterEState", "visited", VisState::VISITED,
                    afterE.vstate[4]);
    runner.checkStr("mission21", "afterEQuestion", "path phase", "Q 2 of 2",
                    afterE.sections[3].lines[0].c_str());
    runner.checkStr("mission21", "afterEPrompt", "path question",
                    "Click the shortest path edges",
                    afterE.sections[3].lines[1].c_str());
    runner.checkInt("mission21", "afterEMistakes", "one wrong click", 1,
                    afterE.mistakes);

    hand->onEdgeClick(6);
    LevelView afterCF;
    hand->view(afterCF);
    runner.checkInt("mission21", "edge6State", "accepted", VisState::ACCEPTED,
                    afterCF.estate[6]);
    runner.checkInt("mission21", "heatCF", "two", 3, afterCF.heat);
    hand->onEdgeClick(1);
    LevelView afterAC;
    hand->view(afterAC);
    runner.checkInt("mission21", "edge1State", "accepted", VisState::ACCEPTED,
                    afterAC.estate[1]);
    runner.checkInt("mission21", "heatAC", "two plus nine", 12, afterAC.heat);
    hand->onEdgeClick(8);
    LevelView complete;
    hand->view(complete);
    runner.checkInt("mission21", "edge8State", "accepted", VisState::ACCEPTED,
                    complete.estate[8]);
    runner.checkInt("mission21", "completeHeat", "two plus nine plus nine",
                    21, complete.heat);
    runner.checkInt("mission21", "completeStatus", "success",
                    MissionStatus::SUCCESS, complete.status);
    runner.checkInt("mission21", "completeStars", "one mistake", 2,
                    complete.stars);
    runner.checkStr("mission21", "completeReference", "expected text", "20",
                    complete.referenceAnswer.c_str());
    runner.checkStr("mission21", "pathLine0", "first clicked", "C-F",
                    complete.sections[2].lines[0].c_str());
    runner.checkStr("mission21", "pathLine1", "second clicked", "A-C",
                    complete.sections[2].lines[1].c_str());
    runner.checkStr("mission21", "pathLine2", "third clicked", "E-F",
                    complete.sections[2].lines[2].c_str());
    delete hand;

    MissionBase* clean = MissionFactory::create(2, 1, message);
    const int settleOrder[6] = {0, 1, 2, 5, 3, 4};
    clickVertices(clean, settleOrder, 6);
    clean->onEdgeClick(1);
    clean->onEdgeClick(6);
    clean->onEdgeClick(8);
    LevelView cleanView;
    clean->view(cleanView);
    runner.checkInt("mission21", "tieOrderStatus", "D before E",
                    MissionStatus::SUCCESS, cleanView.status);
    runner.checkInt("mission21", "tieOrderStars", "no mistakes", 3,
                    cleanView.stars);
    runner.checkInt("mission21", "tieOrderHeat", "path heat", 20,
                    cleanView.heat);
    runner.checkInt("mission21", "tieOrderMistakes", "none", 0,
                    cleanView.mistakes);
    delete clean;

    MissionBase* swapped = MissionFactory::create(2, 1, message);
    const int swappedOrder[6] = {0, 1, 2, 5, 4, 3};
    clickVertices(swapped, swappedOrder, 6);
    swapped->onEdgeClick(8);
    swapped->onEdgeClick(6);
    swapped->onEdgeClick(1);
    LevelView swappedView;
    swapped->view(swappedView);
    runner.checkInt("mission21", "swappedOrderStatus", "E before D",
                    MissionStatus::SUCCESS, swappedView.status);
    runner.checkInt("mission21", "swappedOrderStars", "no mistakes", 3,
                    swappedView.stars);
    runner.checkInt("mission21", "swappedOrderHeat", "path heat", 20,
                    swappedView.heat);
    delete swapped;

    MissionBase* stepped = MissionFactory::create(2, 1, message);
    // Six settles put us in path phase; next Step must take A-C (not E-F).
    for (int i = 0; i < 6; ++i) {
        stepped->step();
    }
    LevelView beforePath;
    stepped->view(beforePath);
    runner.checkStr("mission21", "stepPathPhase", "q2", "Q 2 of 2",
                    beforePath.sections[3].lines[0].c_str());
    stepped->step();
    LevelView firstPath;
    stepped->view(firstPath);
    runner.checkStr("mission21", "stepPathForward", "A-C first", "A-C",
                    firstPath.sections[2].lines[0].c_str());
    stepAll(stepped);
    MissionBase* ran = MissionFactory::create(2, 1, message);
    ran->run();
    LevelView steppedView;
    LevelView ranView;
    stepped->view(steppedView);
    ran->view(ranView);
    runner.checkInt("mission21", "runStepStatus", "same", steppedView.status,
                    ranView.status);
    runner.checkInt("mission21", "runStepStars", "same", steppedView.stars,
                    ranView.stars);
    runner.checkInt("mission21", "runStepHeat", "same", steppedView.heat,
                    ranView.heat);
    runner.checkInt("mission21", "runStepMistakes", "same",
                    steppedView.mistakes, ranView.mistakes);
    runner.checkStr("mission21", "stepPathOrder0", "A-C", "A-C",
                    steppedView.sections[2].lines[0].c_str());
    runner.checkStr("mission21", "stepPathOrder1", "C-F", "C-F",
                    steppedView.sections[2].lines[1].c_str());
    runner.checkStr("mission21", "stepPathOrder2", "E-F", "E-F",
                    steppedView.sections[2].lines[2].c_str());
    delete stepped;
    delete ran;

    LevelDef def;
    runner.checkBool("mission21", "loadLevel", "2.1",
                     LevelManager::load(2, 1, def, message), true);
    def.stages[0].expectedValue = 99;
    Mission2_1* bad = new Mission2_1();
    const bool badOk = bad->init(def, message);
    runner.checkBool("mission21", "badReference", "expected 99", false,
                     badOk);
    runner.checkBool("mission21", "badReferenceMessage", "reference mismatch",
                     true, textHas(message, "reference mismatch"));
    delete bad;

    LevelManager::load(2, 1, def, message);
    Trace quiet;
    quiet.setRecord(false);
    PathResult model;
    Algo::dijkstra(def.stages[0].graph, def.stages[0].source, model, quiet);
    std::string validatorMessage;
    runner.checkBool("mission21", "validatorPath", "fresh dijkstra", true,
                     Validator::checkShortestPath(def.stages[0].graph,
                                                  def.stages[0].source, model,
                                                  validatorMessage));
    runner.checkInt("mission21", "modelCost", "A-C-F-E", 20,
                    model.dist[def.stages[0].target]);
}

static void run1_2Tests(TestRunner& runner) {
    std::string message;
    MissionBase* m12 = MissionFactory::create(1, 2, message);
    runner.checkBool("mission12", "factory12", "1.2", true, m12 != nullptr);
    runner.checkStr("mission12", "factory12Message", "1.2", "ok",
                    message.c_str());
    if (m12 == nullptr) {
        return;
    }
    MissionBase* m21 = MissionFactory::create(2, 1, message);
    runner.checkBool("mission12", "factory21", "2.1", true, m21 != nullptr);
    delete m21;

    LevelView initial;
    m12->view(initial);
    runner.checkInt("mission12", "initialStatus", "playing",
                    MissionStatus::PLAYING, initial.status);
    runner.checkInt("mission12", "initialStage", "stage one", 0,
                    m12->stageIndex());
    runner.checkInt("mission12", "stageCount", "four stages", 4,
                    m12->stageCount());
    runner.checkInt("mission12", "mistakeBudget", "level file", 4,
                    initial.mistakeBudget);
    runner.checkInt("mission12", "initialMistakes", "none", 0,
                    initial.mistakes);
    runner.checkInt("mission12", "initialHeat", "selection", 0, initial.heat);
    runner.checkInt("mission12", "initialCapacity", "selection", 0,
                    initial.capacity);
    runner.checkInt("mission12", "sectionCount", "four panels", 4,
                    initial.sectionCount);
    runner.checkStr("mission12", "queueTitle", "stage one", "QUEUE",
                    initial.sections[0].title.c_str());
    runner.checkStr("mission12", "questionLine", "stage one", "Q 1 of 4",
                    initial.sections[3].lines[0].c_str());
    runner.checkStr("mission12", "questionPrompt", "bfs",
                    "Click the next district to leave the queue",
                    initial.sections[3].lines[1].c_str());
    runner.checkInt("mission12", "questionHighlight", "prompt", 1,
                    initial.sections[3].highlightLine);
    runner.checkStr("mission12", "queueFirst", "source", "A front",
                    initial.sections[0].lines[0].c_str());
    runner.checkInt("mission12", "sourceCurrent", "source", VisState::CURRENT,
                    initial.vstate[0]);
    runner.checkInt("mission12", "graphVertices", "six", 6,
                    initial.vertexCount);
    runner.checkInt("mission12", "graphEdges", "six", 6, initial.edgeCount);
    runner.checkBool("mission12", "canvasBounds", "x 40..820 y 120..640", true,
                     inCanvas(initial));

    const int bfsOrder[6] = {0, 1, 2, 3, 4, 5};
    clickVertices(m12, bfsOrder, 5);
    LevelView bfsFive;
    m12->view(bfsFive);
    runner.checkInt("mission12", "bfsFiveStage", "still stage one", 0,
                    m12->stageIndex());
    runner.checkInt("mission12", "bfsFiveMistakes", "correct", 0,
                    bfsFive.mistakes);
    runner.checkStr("mission12", "bfsFiveQueue", "only F waiting", "F front",
                    bfsFive.sections[0].lines[0].c_str());
    runner.checkInt("mission12", "bfsFiveQueueCount", "one waiting", 1,
                    bfsFive.sections[0].lineCount);
    m12->onVertexClick(5);
    runner.checkInt("mission12", "bfsAdvance", "stage two", 1,
                    m12->stageIndex());
    LevelView stage2;
    m12->view(stage2);
    runner.checkStr("mission12", "stackTitle", "stage two", "STACK",
                    stage2.sections[0].title.c_str());
    runner.checkStr("mission12", "stage2Question", "second", "Q 2 of 4",
                    stage2.sections[3].lines[0].c_str());
    runner.checkStr("mission12", "stage2Prompt", "dfs",
                    "Click the next district the stack discovers",
                    stage2.sections[3].lines[1].c_str());
    runner.checkStr("mission12", "stackStart", "empty until first click",
                    "empty", stage2.sections[0].lines[0].c_str());
    runner.checkInt("mission12", "stage2Status", "playing",
                    MissionStatus::PLAYING, stage2.status);

    const int dfsOrder[6] = {0, 1, 3, 2, 4, 5};
    clickVertices(m12, dfsOrder, 5);
    runner.checkInt("mission12", "dfsFiveStage", "still stage two", 1,
                    m12->stageIndex());
    m12->onVertexClick(5);
    runner.checkInt("mission12", "dfsAdvance", "stage three", 2,
                    m12->stageIndex());
    LevelView stage3;
    m12->view(stage3);
    runner.checkStr("mission12", "componentsTitle", "stage three",
                    "COMPONENTS", stage3.sections[0].title.c_str());
    runner.checkInt("mission12", "choiceCount", "mark before counting", 0,
                    stage3.choiceCount);
    runner.checkInt("mission12", "stage3Vertices", "seven", 7,
                    stage3.vertexCount);
    runner.checkInt("mission12", "stage3Edges", "three", 3, stage3.edgeCount);
    runner.checkStr("mission12", "componentA", "unmarked", "A open",
                    stage3.sections[0].lines[0].c_str());
    runner.checkStr("mission12", "componentF", "unmarked", "F open",
                    stage3.sections[0].lines[5].c_str());
    const int seeds[4] = {0, 3, 5, 6};
    clickVertices(m12, seeds, 4);
    LevelView counted;
    m12->view(counted);
    runner.checkInt("mission12", "choiceCount", "six buttons", 6,
                    counted.choiceCount);
    runner.checkStr("mission12", "choice0", "start two", "2",
                    counted.choices[0].text.c_str());
    runner.checkStr("mission12", "choice2", "answer four", "4",
                    counted.choices[2].text.c_str());
    runner.checkStr("mission12", "choice5", "end seven", "7",
                    counted.choices[5].text.c_str());
    runner.checkBool("mission12", "choiceEnabled", "button two", true,
                     counted.choices[2].enabled);

    m12->onChoice(2);
    runner.checkInt("mission12", "choiceAdvance", "stage four", 3,
                    m12->stageIndex());
    LevelView stage4;
    m12->view(stage4);
    runner.checkStr("mission12", "edgesTitle", "stage four", "EDGES",
                    stage4.sections[0].title.c_str());
    runner.checkInt("mission12", "stage4Vertices", "five", 5,
                    stage4.vertexCount);
    runner.checkInt("mission12", "stage4Edges", "five", 5, stage4.edgeCount);
    runner.checkStr("mission12", "stage4Question", "fourth", "Q 4 of 4",
                    stage4.sections[3].lines[0].c_str());
    runner.checkInt("mission12", "stage4ChoiceCount", "no cycle button", 1,
                    stage4.choiceCount);
    runner.checkStr("mission12", "stage4Choice", "trap", "No cycle",
                    stage4.choices[0].text.c_str());
    m12->onEdgeClick(2);
    LevelView success;
    m12->view(success);
    runner.checkInt("mission12", "finalStatus", "success",
                    MissionStatus::SUCCESS, success.status);
    runner.checkInt("mission12", "finalStars", "no mistakes", 3,
                    success.stars);
    runner.checkInt("mission12", "finalMistakes", "none", 0,
                    success.mistakes);
    runner.checkStr("mission12", "finalReference", "witness edge", "2",
                    success.referenceAnswer.c_str());
    runner.checkBool("mission12", "finalExplanation", "four stages", true,
                     !success.explanation.empty());
    delete m12;

    MissionBase* wrong = MissionFactory::create(1, 2, message);
    wrong->onVertexClick(1);
    LevelView wrongView;
    wrong->view(wrongView);
    runner.checkInt("mission12", "wrongVertexMistakes", "B first", 1,
                    wrongView.mistakes);
    runner.checkInt("mission12", "wrongVertexStage", "unchanged", 0,
                    wrong->stageIndex());
    runner.checkInt("mission12", "wrongVertexStatus", "playing",
                    MissionStatus::PLAYING, wrongView.status);
    runner.checkStr("mission12", "wrongVertexMessage", "retry",
                    "Wrong vertex, try again", wrongView.message.c_str());
    clickVertices(wrong, bfsOrder, 6);
    clickVertices(wrong, dfsOrder, 6);
    const int wrongSeeds[4] = {0, 3, 5, 6};
    clickVertices(wrong, wrongSeeds, 4);
    wrong->onChoice(0);
    LevelView wrongChoice;
    wrong->view(wrongChoice);
    runner.checkInt("mission12", "wrongChoiceMistakes", "second", 2,
                    wrongChoice.mistakes);
    runner.checkInt("mission12", "wrongChoiceStage", "still three", 2,
                    wrong->stageIndex());
    wrong->onChoice(2);
    wrong->onEdgeClick(0);
    LevelView wrongEdge;
    wrong->view(wrongEdge);
    runner.checkInt("mission12", "wrongEdgeMistakes", "third", 3,
                    wrongEdge.mistakes);
    runner.checkInt("mission12", "wrongEdgeStatus", "playing",
                    MissionStatus::PLAYING, wrongEdge.status);
    wrong->onEdgeClick(2);
    LevelView threeMistakes;
    threeMistakes = wrongEdge;
    wrong->view(threeMistakes);
    runner.checkInt("mission12", "threeMistakesStatus", "success",
                    MissionStatus::SUCCESS, threeMistakes.status);
    runner.checkInt("mission12", "threeMistakesStars", "one star", 1,
                    threeMistakes.stars);
    runner.checkInt("mission12", "threeMistakesCount", "carried over", 3,
                    threeMistakes.mistakes);
    delete wrong;

    MissionBase* failed = MissionFactory::create(1, 2, message);
    for (int i = 0; i < 4; ++i) {
        failed->onVertexClick(1);
    }
    LevelView failedView;
    failed->view(failedView);
    runner.checkInt("mission12", "budgetMistakes", "four", 4,
                    failedView.mistakes);
    runner.checkInt("mission12", "budgetStatus", "failed",
                    MissionStatus::FAILED, failedView.status);
    failed->restart();
    LevelView failedRestart;
    failed->view(failedRestart);
    runner.checkInt("mission12", "restartStatus", "playing",
                    MissionStatus::PLAYING, failedRestart.status);
    runner.checkInt("mission12", "restartMistakes", "none", 0,
                    failedRestart.mistakes);
    runner.checkInt("mission12", "restartStage", "first", 0,
                    failed->stageIndex());
    delete failed;

    MissionBase* stepped = MissionFactory::create(1, 2, message);
    stepAll(stepped);
    MissionBase* ran = MissionFactory::create(1, 2, message);
    ran->run();
    LevelView steppedView;
    LevelView ranView;
    stepped->view(steppedView);
    ran->view(ranView);
    runner.checkInt("mission12", "runStepStatus", "same", steppedView.status,
                    ranView.status);
    runner.checkInt("mission12", "runStepStars", "same", steppedView.stars,
                    ranView.stars);
    runner.checkInt("mission12", "runStepMistakes", "same",
                    steppedView.mistakes, ranView.mistakes);
    runner.checkBool("mission12", "runStepReference", "same", true,
                     steppedView.referenceAnswer == ranView.referenceAnswer);
    delete stepped;
    delete ran;

    LevelDef def;
    runner.checkBool("mission12", "loadLevel", "1.2",
                     LevelManager::load(1, 2, def, message), true);
    def.stages[2].expectedValue = 99;
    Mission1_2* bad = new Mission1_2();
    const bool badOk = bad->init(def, message);
    runner.checkBool("mission12", "badReference", "stage three expected 99",
                     false, badOk);
    runner.checkBool("mission12", "badReferenceMessage", "reference mismatch",
                     true, textHas(message, "reference mismatch"));
    delete bad;

    LevelManager::load(1, 2, def, message);
    def.stages[3].expectedValue = 99;
    Mission1_2 badWitness;
    const bool badWitnessOk = badWitness.init(def, message);
    runner.checkBool("mission12", "badWitness", "stage four expected 99",
                     false, badWitnessOk);
    runner.checkBool("mission12", "badWitnessMessage", "reference mismatch",
                     true, textHas(message, "reference mismatch"));
}

void runMission2_1_1_2Tests(TestRunner& runner) {
    run2_1Tests(runner);
    run1_2Tests(runner);
}
