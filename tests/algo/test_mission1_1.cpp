#include "../harness/TestRunner.h"
#include "tests.h"

#include "game/LevelManager.h"
#include "game/MissionApi.h"
#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "game/missions/Mission1_1.h"

#include <string>

static bool textHas(const std::string& text, const char* part) {
    return text.find(part) != std::string::npos;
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

static bool allEdgesNormal(const LevelView& view) {
    for (int i = 0; i < view.edgeCount; ++i) {
        if (view.estate[i] != VisState::NORMAL) {
            return false;
        }
    }
    return true;
}

static std::string mismatchLevel() {
    return "{\"levels\":[{\"act\":1,\"level\":1,\"title\":\"Mismatch\",\"mission\":\"Check degree\",\"scoreMode\":\"selection\",\"mistakeBudget\":3,\"stages\":[{\"prompt\":\"Degree check\",\"graph\":{\"vertices\":[{\"label\":\"A\",\"x\":40,\"y\":120},{\"label\":\"B\",\"x\":140,\"y\":160},{\"label\":\"C\",\"x\":240,\"y\":200},{\"label\":\"D\",\"x\":340,\"y\":240},{\"label\":\"E\",\"x\":440,\"y\":280}],\"edges\":[{\"from\":0,\"to\":1,\"weight\":1},{\"from\":0,\"to\":2,\"weight\":2},{\"from\":1,\"to\":2,\"weight\":3},{\"from\":2,\"to\":3,\"weight\":4},{\"from\":3,\"to\":4,\"weight\":5}]},\"expected\":{\"value\":99,\"text\":\"99\",\"list\":[0,1,3]}}]}]}";
}

static std::string ringLevel() {
    return "{\"levels\":[{\"act\":1,\"level\":1,\"title\":\"Ring\",\"mission\":\"Walk the ring\",\"scoreMode\":\"selection\",\"mistakeBudget\":3,\"stages\":[{\"prompt\":\"Ring degree\",\"graph\":{\"vertices\":[{\"label\":\"A\",\"x\":100,\"y\":200},{\"label\":\"B\",\"x\":200,\"y\":160},{\"label\":\"C\",\"x\":300,\"y\":200},{\"label\":\"D\",\"x\":400,\"y\":260},{\"label\":\"E\",\"x\":500,\"y\":320},{\"label\":\"F\",\"x\":200,\"y\":360}],\"edges\":[{\"from\":0,\"to\":1,\"weight\":1},{\"from\":1,\"to\":2,\"weight\":1},{\"from\":2,\"to\":3,\"weight\":1},{\"from\":3,\"to\":4,\"weight\":1},{\"from\":4,\"to\":5,\"weight\":1},{\"from\":0,\"to\":5,\"weight\":1}]},\"expected\":{\"value\":2,\"text\":\"2\",\"list\":[]}}]}]}";
}

static Mission1_1* makeFromText(const std::string& text, std::string& message) {
    LevelDef* def = new LevelDef();
    if (!LevelManager::loadFromText(text, 1, 1, *def, message)) {
        delete def;
        return nullptr;
    }
    Mission1_1* mission = new Mission1_1();
    if (!mission->init(*def, message)) {
        delete mission;
        delete def;
        return nullptr;
    }
    delete def;
    return mission;
}

static void playCorrect(MissionBase* mission) {
    mission->onChoice(2);
    mission->onVertexClick(1);
    mission->onChoice(1);
    mission->onChoice(2);
}

void runMission1_1Tests(TestRunner& runner) {
    std::string message;
    MissionBase* real = MissionFactory::create(1, 1, message);
    runner.checkBool("mission11", "factoryCreate", "1.1", true, real != nullptr);
    runner.checkStr("mission11", "factoryMessage", "1.1", "ok", message.c_str());
    if (real == nullptr) {
        return;
    }

    LevelView initial;
    real->view(initial);
    runner.checkInt("mission11", "initialSections", "four panels", 4, initial.sectionCount);
    runner.checkInt("mission11", "initialStatus", "playing", MissionStatus::PLAYING, initial.status);
    runner.checkInt("mission11", "initialStars", "none", 0, initial.stars);
    runner.checkInt("mission11", "initialMistakes", "none", 0, initial.mistakes);
    runner.checkInt("mission11", "initialChoiceCount", "six", 6, initial.choiceCount);
    runner.checkStr("mission11", "choice0", "numeric start", "1", initial.choices[0].text.c_str());
    runner.checkStr("mission11", "choice2", "answer", "3", initial.choices[2].text.c_str());
    runner.checkStr("mission11", "choice5", "numeric end", "6", initial.choices[5].text.c_str());
    runner.checkBool("mission11", "choice2Enabled", "answer", true, initial.choices[2].enabled);
    runner.checkBool("mission11", "choice5Enabled", "numeric end", true, initial.choices[5].enabled);
    runner.checkStr("mission11", "questionLine0", "first question", "Q 1 of 4", initial.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "questionPrompt", "degree C", "How many streets touch district C", initial.sections[3].lines[1].c_str());
    runner.checkInt("mission11", "questionHighlight", "prompt line", 1, initial.sections[3].highlightLine);
    runner.checkInt("mission11", "initialV2", "frontier", VisState::FRONTIER, initial.vstate[2]);
    runner.checkInt("mission11", "initialV0", "normal", VisState::NORMAL, initial.vstate[0]);
    runner.checkInt("mission11", "initialV4", "normal", VisState::NORMAL, initial.vstate[4]);
    runner.checkBool("mission11", "initialEdgesNormal", "all edges", true, allEdgesNormal(initial));
    runner.checkStr("mission11", "objective", "stage prompt", "How many streets touch district C", initial.objective.c_str());
    runner.checkStr("mission11", "initialMessage", "empty", "", initial.message.c_str());
    runner.checkStr("mission11", "initialReference", "empty", "", initial.referenceAnswer.c_str());
    runner.checkStr("mission11", "initialExplanation", "empty", "", initial.explanation.c_str());
    runner.checkInt("mission11", "initialHeat", "selection", 0, initial.heat);
    runner.checkInt("mission11", "initialCapacity", "selection", 0, initial.capacity);
    runner.checkInt("mission11", "mistakeBudget", "level file", 3, initial.mistakeBudget);
    runner.checkInt("mission11", "traceSize", "four questions plus done", 5, real->traceSize());

    runner.checkStr("mission11", "adjTitle", "panel 0", "ADJACENCY", initial.sections[0].title.c_str());
    runner.checkStr("mission11", "adjA", "neighbours", "A: B C", initial.sections[0].lines[0].c_str());
    runner.checkStr("mission11", "adjB", "neighbours", "B: A C", initial.sections[0].lines[1].c_str());
    runner.checkStr("mission11", "adjC", "neighbours", "C: A B D", initial.sections[0].lines[2].c_str());
    runner.checkStr("mission11", "adjD", "neighbours", "D: C E", initial.sections[0].lines[3].c_str());
    runner.checkStr("mission11", "adjE", "neighbours", "E: D", initial.sections[0].lines[4].c_str());
    runner.checkStr("mission11", "matrixTitle", "panel 1", "MATRIX", initial.sections[1].title.c_str());
    runner.checkStr("mission11", "matrixHeader", "labels", "  A B C D E", initial.sections[1].lines[0].c_str());
    runner.checkStr("mission11", "matrixRowA", "weights", "A - 1 2 - -", initial.sections[1].lines[1].c_str());
    runner.checkStr("mission11", "matrixRowC", "weights", "C 2 3 - 4 -", initial.sections[1].lines[3].c_str());
    runner.checkStr("mission11", "edgesTitle", "panel 2", "EDGES", initial.sections[2].title.c_str());
    runner.checkStr("mission11", "edgeLine0", "first edge", "e0: A-B w1", initial.sections[2].lines[0].c_str());
    runner.checkStr("mission11", "edgeLine4", "last edge", "e4: D-E w5", initial.sections[2].lines[4].c_str());
    runner.checkStr("mission11", "questionTitle", "panel 3", "QUESTION", initial.sections[3].title.c_str());

    const Graph& g = real->graph();
    runner.checkInt("mission11", "graphVertices", "level 1.1", 5, g.vertexCount());
    runner.checkInt("mission11", "graphEdges", "level 1.1", 5, g.edgeCount());
    bool inCanvas = true;
    for (int i = 0; i < g.vertexCount(); ++i) {
        const Vertex& v = g.vertex(i);
        if (v.x < 40 || v.x > 820 || v.y < 120 || v.y > 640) {
            inCanvas = false;
        }
    }
    runner.checkBool("mission11", "canvasBounds", "x 40..820 y 120..640", true, inCanvas);
    runner.checkBool("mission11", "relativeLayout", "A left B top C middle D right E bottom-right", true,
                     g.vertex(0).x < g.vertex(1).x &&
                     g.vertex(1).y < g.vertex(2).y &&
                     g.vertex(2).x < g.vertex(3).x &&
                     g.vertex(3).y < g.vertex(4).y);
    const int expectedWeights[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; ++i) {
        const std::string caseName = "weight" + std::to_string(i);
        runner.checkInt("mission11", caseName.c_str(), "edge weight", expectedWeights[i], g.edge(i).weight);
    }

    real->onChoice(0);
    LevelView wrongFirst;
    real->view(wrongFirst);
    runner.checkInt("mission11", "wrongQ1Mistakes", "one", 1, wrongFirst.mistakes);
    runner.checkInt("mission11", "wrongQ1Status", "playing", MissionStatus::PLAYING, wrongFirst.status);
    runner.checkStr("mission11", "wrongQ1Question", "unchanged", "Q 1 of 4", wrongFirst.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "wrongQ1Prompt", "unchanged", initial.sections[3].lines[1].c_str(), wrongFirst.sections[3].lines[1].c_str());
    runner.checkStr("mission11", "wrongQ1Message", "retry", "Wrong answer, try again", wrongFirst.message.c_str());

    real->onVertexClick(1);
    LevelView ignoredVertex;
    real->view(ignoredVertex);
    runner.checkInt("mission11", "ignoredVertexMistakes", "unchanged", 1, ignoredVertex.mistakes);
    runner.checkStr("mission11", "ignoredVertexQuestion", "unchanged", "Q 1 of 4", ignoredVertex.sections[3].lines[0].c_str());
    runner.checkInt("mission11", "ignoredVertexFrontier", "still C", VisState::FRONTIER, ignoredVertex.vstate[2]);

    real->restart();
    LevelView restarted;
    real->view(restarted);
    runner.checkBool("mission11", "restartVertices", "initial states", true, sameVertexStates(initial, restarted));
    runner.checkBool("mission11", "restartEdges", "initial states", true, sameEdgeStates(initial, restarted));
    runner.checkInt("mission11", "restartStatus", "playing", MissionStatus::PLAYING, restarted.status);
    runner.checkInt("mission11", "restartStars", "none", 0, restarted.stars);
    runner.checkInt("mission11", "restartMistakes", "none", 0, restarted.mistakes);
    runner.checkStr("mission11", "restartMessage", "empty", "", restarted.message.c_str());
    runner.checkInt("mission11", "restartChoiceCount", "six", 6, restarted.choiceCount);
    runner.checkStr("mission11", "restartQuestionLine", "first", "Q 1 of 4", restarted.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "restartPrompt", "first", initial.sections[3].lines[1].c_str(), restarted.sections[3].lines[1].c_str());
    delete real;

    MissionBase* hand = MissionFactory::create(1, 1, message);
    hand->onChoice(2);
    LevelView q2View;
    hand->view(q2View);
    runner.checkStr("mission11", "q2Line", "second question", "Q 2 of 4", q2View.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "q2Prompt", "next to A", "Click a district next to A", q2View.sections[3].lines[1].c_str());
    runner.checkInt("mission11", "q2OldFrontier", "normal", VisState::NORMAL, q2View.vstate[2]);
    runner.checkBool("mission11", "q2ChoicesDisabled", "choice ignored", false, q2View.choices[0].enabled);
    runner.checkInt("mission11", "q2ChoiceCount", "six disabled slots", 6, q2View.choiceCount);

    hand->onChoice(0);
    LevelView q2Ignored;
    hand->view(q2Ignored);
    runner.checkInt("mission11", "q2ChoiceMistakes", "unchanged", 0, q2Ignored.mistakes);
    runner.checkStr("mission11", "q2ChoicePrompt", "unchanged", "Click a district next to A", q2Ignored.sections[3].lines[1].c_str());

    hand->onVertexClick(1);
    LevelView q3View;
    hand->view(q3View);
    runner.checkStr("mission11", "q3Line", "third question", "Q 3 of 4", q3View.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "q3Prompt", "first absent pair", "Is there a street between A and D", q3View.sections[3].lines[1].c_str());
    runner.checkInt("mission11", "q3VisitedNeighbour", "B", VisState::VISITED, q3View.vstate[1]);
    runner.checkInt("mission11", "q3FrontierA", "A", VisState::FRONTIER, q3View.vstate[0]);
    runner.checkInt("mission11", "q3FrontierD", "D", VisState::FRONTIER, q3View.vstate[3]);
    runner.checkStr("mission11", "q3YesText", "button 0", "YES", q3View.choices[0].text.c_str());
    runner.checkBool("mission11", "q3YesEnabled", "button 0", true, q3View.choices[0].enabled);
    runner.checkStr("mission11", "q3NoText", "button 1", "NO", q3View.choices[1].text.c_str());
    runner.checkBool("mission11", "q3OtherDisabled", "button 2", false, q3View.choices[2].enabled);

    hand->onChoice(1);
    LevelView q4View;
    hand->view(q4View);
    runner.checkStr("mission11", "q4Line", "fourth question", "Q 4 of 4", q4View.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "q4Prompt", "edge list", "How many streets are in the edge list", q4View.sections[3].lines[1].c_str());
    runner.checkInt("mission11", "q4FrontierA", "cleared", VisState::NORMAL, q4View.vstate[0]);
    runner.checkInt("mission11", "q4FrontierD", "cleared", VisState::NORMAL, q4View.vstate[3]);
    runner.checkInt("mission11", "q4VisitedNeighbour", "kept", VisState::VISITED, q4View.vstate[1]);
    runner.checkStr("mission11", "q4Choice0", "numeric start", "3", q4View.choices[0].text.c_str());
    runner.checkStr("mission11", "q4Choice2", "answer", "5", q4View.choices[2].text.c_str());
    runner.checkStr("mission11", "q4Choice5", "numeric end", "8", q4View.choices[5].text.c_str());

    hand->onChoice(2);
    LevelView handFinal;
    hand->view(handFinal);
    runner.checkInt("mission11", "handStatus", "success", MissionStatus::SUCCESS, handFinal.status);
    runner.checkInt("mission11", "handStars", "no mistakes", 3, handFinal.stars);
    runner.checkStr("mission11", "handReference", "expected text", "3", handFinal.referenceAnswer.c_str());
    runner.checkInt("mission11", "handMistakes", "none", 0, handFinal.mistakes);
    runner.checkStr("mission11", "handMessage", "correct", "Correct", handFinal.message.c_str());
    runner.checkStr("mission11", "handExplanation", "degree summary",
                    "Degree counts the streets at a district. The adjacency list, the matrix and the edge list describe the same graph.",
                    handFinal.explanation.c_str());
    runner.checkInt("mission11", "handChoiceCount", "six", 6, handFinal.choiceCount);
    runner.checkBool("mission11", "handEdgesNormal", "untouched", true, allEdgesNormal(handFinal));
    delete hand;

    MissionBase* oneWrong = MissionFactory::create(1, 1, message);
    oneWrong->onChoice(0);
    playCorrect(oneWrong);
    LevelView oneWrongFinal;
    oneWrong->view(oneWrongFinal);
    runner.checkInt("mission11", "oneWrongStatus", "success", MissionStatus::SUCCESS, oneWrongFinal.status);
    runner.checkInt("mission11", "oneWrongStars", "two", 2, oneWrongFinal.stars);
    runner.checkInt("mission11", "oneWrongMistakes", "one", 1, oneWrongFinal.mistakes);
    delete oneWrong;

    MissionBase* twoWrong = MissionFactory::create(1, 1, message);
    twoWrong->onChoice(0);
    twoWrong->onChoice(0);
    playCorrect(twoWrong);
    LevelView twoWrongFinal;
    twoWrong->view(twoWrongFinal);
    runner.checkInt("mission11", "twoWrongStatus", "success", MissionStatus::SUCCESS, twoWrongFinal.status);
    runner.checkInt("mission11", "twoWrongStars", "one", 1, twoWrongFinal.stars);
    runner.checkInt("mission11", "twoWrongMistakes", "two", 2, twoWrongFinal.mistakes);
    delete twoWrong;

    MissionBase* lateWrong = MissionFactory::create(1, 1, message);
    lateWrong->onChoice(2);
    lateWrong->onVertexClick(1);
    lateWrong->onChoice(1);
    lateWrong->onChoice(0);
    LevelView lateWrongView;
    lateWrong->view(lateWrongView);
    runner.checkInt("mission11", "lateWrongMistakes", "one", 1, lateWrongView.mistakes);
    runner.checkInt("mission11", "lateWrongStatus", "playing", MissionStatus::PLAYING, lateWrongView.status);
    runner.checkStr("mission11", "lateWrongLine", "still fourth", "Q 4 of 4", lateWrongView.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "lateWrongMessage", "retry", "Wrong answer, try again", lateWrongView.message.c_str());
    lateWrong->onChoice(2);
    LevelView lateWrongFinal;
    lateWrong->view(lateWrongFinal);
    runner.checkInt("mission11", "lateWrongRecovered", "success", MissionStatus::SUCCESS, lateWrongFinal.status);
    runner.checkInt("mission11", "lateWrongRecoveredStars", "two", 2, lateWrongFinal.stars);
    delete lateWrong;

    MissionBase* failed = MissionFactory::create(1, 1, message);
    failed->onChoice(0);
    failed->onChoice(0);
    failed->onChoice(0);
    LevelView failedView;
    failed->view(failedView);
    runner.checkInt("mission11", "failedStatus", "budget reached", MissionStatus::FAILED, failedView.status);
    runner.checkInt("mission11", "failedStars", "none", 0, failedView.stars);
    runner.checkInt("mission11", "failedMistakes", "three", 3, failedView.mistakes);
    runner.checkStr("mission11", "failedLine", "still first", "Q 1 of 4", failedView.sections[3].lines[0].c_str());
    failed->onChoice(2);
    LevelView failedAfter;
    failed->view(failedAfter);
    runner.checkInt("mission11", "failedAfterStatus", "unchanged", MissionStatus::FAILED, failedAfter.status);
    runner.checkInt("mission11", "failedAfterStars", "unchanged", 0, failedAfter.stars);
    runner.checkInt("mission11", "failedAfterMistakes", "unchanged", 3, failedAfter.mistakes);
    runner.checkBool("mission11", "failedAfterStates", "unchanged", true,
                     sameVertexStates(failedView, failedAfter) &&
                     sameEdgeStates(failedView, failedAfter));
    delete failed;

    MissionBase* q2Wrong = MissionFactory::create(1, 1, message);
    q2Wrong->onChoice(2);
    q2Wrong->onVertexClick(0);
    LevelView q2Self;
    q2Wrong->view(q2Self);
    runner.checkInt("mission11", "q2SelfMistakes", "one", 1, q2Self.mistakes);
    runner.checkInt("mission11", "q2SelfStatus", "playing", MissionStatus::PLAYING, q2Self.status);
    runner.checkStr("mission11", "q2SelfLine", "unchanged", "Q 2 of 4", q2Self.sections[3].lines[0].c_str());
    runner.checkInt("mission11", "q2SelfRejected", "A", VisState::REJECTED, q2Self.vstate[0]);
    q2Wrong->onVertexClick(3);
    LevelView q2Other;
    q2Wrong->view(q2Other);
    runner.checkInt("mission11", "q2OtherMistakes", "two", 2, q2Other.mistakes);
    runner.checkInt("mission11", "q2OtherOldRejected", "cleared", VisState::NORMAL, q2Other.vstate[0]);
    runner.checkInt("mission11", "q2OtherRejected", "D", VisState::REJECTED, q2Other.vstate[3]);
    runner.checkStr("mission11", "q2OtherLine", "unchanged", "Q 2 of 4", q2Other.sections[3].lines[0].c_str());
    q2Wrong->onVertexClick(1);
    LevelView q2Recovered;
    q2Wrong->view(q2Recovered);
    runner.checkStr("mission11", "q2RecoveredLine", "third", "Q 3 of 4", q2Recovered.sections[3].lines[0].c_str());
    runner.checkInt("mission11", "q2RecoveredVisited", "B", VisState::VISITED, q2Recovered.vstate[1]);
    runner.checkInt("mission11", "q2RecoveredFrontier", "D", VisState::FRONTIER, q2Recovered.vstate[3]);
    q2Wrong->onChoice(1);
    q2Wrong->onChoice(2);
    LevelView q2WrongFinal;
    q2Wrong->view(q2WrongFinal);
    runner.checkInt("mission11", "q2WrongFinalStatus", "success", MissionStatus::SUCCESS, q2WrongFinal.status);
    runner.checkInt("mission11", "q2WrongFinalStars", "one", 1, q2WrongFinal.stars);
    runner.checkInt("mission11", "q2WrongFinalMistakes", "two", 2, q2WrongFinal.mistakes);
    delete q2Wrong;

    MissionBase* q3Wrong = MissionFactory::create(1, 1, message);
    q3Wrong->onChoice(2);
    q3Wrong->onVertexClick(1);
    q3Wrong->onChoice(0);
    LevelView q3WrongView;
    q3Wrong->view(q3WrongView);
    runner.checkInt("mission11", "q3WrongMistakes", "one", 1, q3WrongView.mistakes);
    runner.checkInt("mission11", "q3WrongStatus", "playing", MissionStatus::PLAYING, q3WrongView.status);
    runner.checkStr("mission11", "q3WrongLine", "still third", "Q 3 of 4", q3WrongView.sections[3].lines[0].c_str());
    runner.checkStr("mission11", "q3WrongMessage", "retry", "Wrong answer, try again", q3WrongView.message.c_str());
    q3Wrong->onChoice(1);
    q3Wrong->onChoice(2);
    LevelView q3WrongFinal;
    q3Wrong->view(q3WrongFinal);
    runner.checkInt("mission11", "q3WrongFinalStatus", "success", MissionStatus::SUCCESS, q3WrongFinal.status);
    runner.checkInt("mission11", "q3WrongFinalStars", "two", 2, q3WrongFinal.stars);
    delete q3Wrong;

    MissionBase* runMission = MissionFactory::create(1, 1, message);
    runMission->run();
    LevelView runView;
    runMission->view(runView);
    runner.checkInt("mission11", "runStatus", "success", MissionStatus::SUCCESS, runView.status);
    runner.checkInt("mission11", "runStars", "three", 3, runView.stars);
    runner.checkStr("mission11", "runReference", "expected text", "3", runView.referenceAnswer.c_str());
    runner.checkInt("mission11", "runMistakes", "none", 0, runView.mistakes);
    runner.checkBool("mission11", "runMatchesHandVertices", "same states", true, sameVertexStates(handFinal, runView));
    runner.checkBool("mission11", "runMatchesHandEdges", "same states", true, sameEdgeStates(handFinal, runView));
    delete runMission;

    MissionBase* stepMission = MissionFactory::create(1, 1, message);
    stepMission->step();
    stepMission->step();
    stepMission->step();
    stepMission->step();
    LevelView afterFour;
    stepMission->view(afterFour);
    runner.checkInt("mission11", "afterFourStatus", "playing", MissionStatus::PLAYING, afterFour.status);
    runner.checkInt("mission11", "afterFourStepIndex", "four", 4, stepMission->stepIndex());
    runner.checkStr("mission11", "afterFourLine", "fourth", "Q 4 of 4", afterFour.sections[3].lines[0].c_str());
    runner.checkInt("mission11", "afterFourVisited", "B", VisState::VISITED, afterFour.vstate[1]);
    stepMission->step();
    LevelView steppedFinal;
    stepMission->view(steppedFinal);
    runner.checkInt("mission11", "steppedStatus", "success", MissionStatus::SUCCESS, steppedFinal.status);
    runner.checkInt("mission11", "steppedStars", "three", 3, steppedFinal.stars);
    runner.checkInt("mission11", "steppedStepIndex", "done", 5, stepMission->stepIndex());
    runner.checkBool("mission11", "steppedMatchesHand", "same vertices", true, sameVertexStates(handFinal, steppedFinal));
    runner.checkBool("mission11", "steppedMatchesHandEdges", "same edges", true, sameEdgeStates(handFinal, steppedFinal));
    runner.checkBool("mission11", "runMatchesStepped", "same vertices", true, sameVertexStates(runView, steppedFinal));
    stepMission->step();
    LevelView afterEnd;
    stepMission->view(afterEnd);
    runner.checkInt("mission11", "afterEndStatus", "unchanged", MissionStatus::SUCCESS, afterEnd.status);
    runner.checkInt("mission11", "afterEndStars", "unchanged", 3, afterEnd.stars);
    runner.checkInt("mission11", "afterEndStepIndex", "unchanged", 5, stepMission->stepIndex());
    runner.checkBool("mission11", "afterEndStates", "unchanged", true,
                     sameVertexStates(steppedFinal, afterEnd) &&
                     sameEdgeStates(steppedFinal, afterEnd));
    delete stepMission;

    LevelDef* badDef = new LevelDef();
    const bool badLoaded = LevelManager::loadFromText(mismatchLevel(), 1, 1, *badDef, message);
    runner.checkBool("mission11", "mismatchLoad", "level text", true, badLoaded);
    Mission1_1* badMission = new Mission1_1();
    const bool badInit = badMission->init(*badDef, message);
    runner.checkBool("mission11", "mismatchInit", "rejected", false, badInit);
    runner.checkBool("mission11", "mismatchMessagePart", "reference mismatch", true, textHas(message, "reference mismatch"));
    runner.checkStr("mission11", "mismatchMessage", "model and file",
                    "reference mismatch: model degree 3, level file 99", message.c_str());
    delete badMission;
    delete badDef;

    MissionBase* missing = MissionFactory::create(9, 9, message);
    runner.checkBool("mission11", "missingMission", "9.9", true, missing == nullptr);
    runner.checkBool("mission11", "missingMessage", "not found or cannot open", true,
                     textHas(message, "not found") || textHas(message, "cannot open"));
    delete missing;

    MissionBase* notImplemented = MissionFactory::create(2, 1, message);
    runner.checkBool("mission11", "notImplementedMission", "2.1", true, notImplemented == nullptr);
    runner.checkBool("mission11", "notImplementedMessage", "not implemented or not found", true,
                     textHas(message, "not implemented") || textHas(message, "not found"));
    delete notImplemented;

    Mission1_1* ring = makeFromText(ringLevel(), message);
    runner.checkBool("mission11", "ringInit", "six vertex ring", true, ring != nullptr);
    if (ring != nullptr) {
        LevelView ringInitial;
        ring->view(ringInitial);
        runner.checkStr("mission11", "ringQ1Prompt", "lowest id tie", "How many streets touch district A", ringInitial.sections[3].lines[1].c_str());
        runner.checkInt("mission11", "ringQ1Frontier", "A", VisState::FRONTIER, ringInitial.vstate[0]);
        runner.checkStr("mission11", "ringQ1Choice0", "zero start", "0", ringInitial.choices[0].text.c_str());
        runner.checkStr("mission11", "ringQ1Choice2", "degree two", "2", ringInitial.choices[2].text.c_str());
        ring->onChoice(2);
        LevelView ringQ2;
        ring->view(ringQ2);
        runner.checkStr("mission11", "ringQ2Line", "second", "Q 2 of 4", ringQ2.sections[3].lines[0].c_str());
        ring->onVertexClick(1);
        LevelView ringQ3;
        ring->view(ringQ3);
        runner.checkStr("mission11", "ringQ3Prompt", "first absent pair", "Is there a street between A and C", ringQ3.sections[3].lines[1].c_str());
        runner.checkInt("mission11", "ringQ3FrontierA", "A", VisState::FRONTIER, ringQ3.vstate[0]);
        runner.checkInt("mission11", "ringQ3FrontierC", "C", VisState::FRONTIER, ringQ3.vstate[2]);
        runner.checkInt("mission11", "ringQ3VisitedB", "B", VisState::VISITED, ringQ3.vstate[1]);
        runner.checkStr("mission11", "ringQ3No", "answer", "NO", ringQ3.choices[1].text.c_str());
        ring->onChoice(1);
        LevelView ringQ4;
        ring->view(ringQ4);
        runner.checkStr("mission11", "ringQ4Line", "fourth", "Q 4 of 4", ringQ4.sections[3].lines[0].c_str());
        runner.checkStr("mission11", "ringQ4Choice0", "six minus two", "4", ringQ4.choices[0].text.c_str());
        runner.checkStr("mission11", "ringQ4Choice2", "edge count", "6", ringQ4.choices[2].text.c_str());
        runner.checkStr("mission11", "ringQ4Choice5", "numeric end", "9", ringQ4.choices[5].text.c_str());
        ring->onChoice(2);
        LevelView ringFinal;
        ring->view(ringFinal);
        runner.checkInt("mission11", "ringFinalStatus", "success", MissionStatus::SUCCESS, ringFinal.status);
        runner.checkInt("mission11", "ringFinalStars", "three", 3, ringFinal.stars);
        runner.checkInt("mission11", "ringFinalMistakes", "none", 0, ringFinal.mistakes);
        delete ring;
    }
}
