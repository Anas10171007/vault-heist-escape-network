#include "../harness/TestRunner.h"
#include "tests.h"

#include "game/MissionApi.h"
#include "game/MissionBase.h"
#include "game/MissionFactory.h"

#include <string>

void runMissionBTests(TestRunner& runner) {
    std::string message;

    MissionBase* m31 = MissionFactory::create(3, 1, message);
    runner.checkBool("missionB", "factory31", "3.1", true, m31 != nullptr);
    runner.checkStr("missionB", "factory31Msg", "3.1", "ok", message.c_str());
    if (m31 != nullptr) {
        LevelView start;
        m31->view(start);
        runner.checkInt("missionB", "start31Choices", "Accept/Reject", 2,
                        start.choiceCount);
        runner.checkStr("missionB", "start31Accept", "Accept", "Accept",
                        start.choices[0].text.c_str());
        runner.checkStr("missionB", "start31Reject", "Reject", "Reject",
                        start.choices[1].text.c_str());
        // Lightest edge A-C (e1) is current; order is w1,w2,w3,w4,w5,w8.
        runner.checkInt("missionB", "start31Current", "A-C", VisState::CURRENT,
                        start.estate[1]);
        runner.checkStr("missionB", "start31Order0", "first", "e1 A-C w1 >",
                        start.sections[0].lines[0].c_str());

        // Wrong: reject the needed A-C edge.
        m31->onChoice(1);
        LevelView wrong;
        m31->view(wrong);
        runner.checkInt("missionB", "wrong31Mistakes", "one", 1, wrong.mistakes);
        runner.checkInt("missionB", "wrong31StillCurrent", "still A-C",
                        VisState::CURRENT, wrong.estate[1]);

        // Correct Kruskal walk: A A A R A R
        m31->restart();
        const int choices[6] = {0, 0, 0, 1, 0, 1};
        for (int i = 0; i < 6; ++i) {
            m31->onChoice(choices[i]);
        }
        LevelView hand;
        m31->view(hand);
        runner.checkInt("missionB", "hand31Status", "success",
                        MissionStatus::SUCCESS, hand.status);
        runner.checkInt("missionB", "hand31Stars", "three", 3, hand.stars);
        runner.checkInt("missionB", "hand31Mistakes", "none", 0, hand.mistakes);
        runner.checkStr("missionB", "hand31ChosenWeight", "11", "weight 11",
                        hand.sections[2].lines[0].c_str());

        m31->restart();
        m31->run();
        LevelView view;
        m31->view(view);
        runner.checkInt("missionB", "run31Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run31Stars", "three", 3, view.stars);
        delete m31;
    }

    MissionBase* m32 = MissionFactory::create(3, 2, message);
    runner.checkBool("missionB", "factory32", "3.2", true, m32 != nullptr);
    if (m32 != nullptr) {
        m32->run();
        LevelView view;
        m32->view(view);
        runner.checkInt("missionB", "run32Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run32Stars", "three", 3, view.stars);
        delete m32;
    }

    MissionBase* m51 = MissionFactory::create(5, 1, message);
    runner.checkBool("missionB", "factory51", "5.1", true, m51 != nullptr);
    if (m51 != nullptr) {
        LevelView start51;
        m51->view(start51);
        runner.checkStr("missionB", "start51Edges", "all edges, not the answer",
                        "EDGES", start51.sections[0].title.c_str());
        runner.checkInt("missionB", "start51EdgeLines", "five streets", 5,
                        start51.sections[0].lineCount);
        m51->onEdgeClick(0);
        m51->step();
        LevelView mid51;
        m51->view(mid51);
        runner.checkInt("missionB", "mid51Stage", "articulation stage", 1,
                        m51->stageIndex());
        runner.checkInt("missionB", "mid51Mistakes", "carried", 1, mid51.mistakes);
        runner.checkStr("missionB", "mid51Vertices", "all vertices", "VERTICES",
                        mid51.sections[0].title.c_str());
        m51->step();
        LevelView view;
        m51->view(view);
        runner.checkInt("missionB", "run51Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run51Stars", "one mistake", 2, view.stars);
        runner.checkInt("missionB", "run51Mistakes", "still one", 1, view.mistakes);
        delete m51;
    }

    MissionBase* m52 = MissionFactory::create(5, 2, message);
    runner.checkBool("missionB", "factory52", "5.2", true, m52 != nullptr);
    if (m52 != nullptr) {
        LevelView start52;
        m52->view(start52);
        runner.checkStr("missionB", "start52Residual", "capacities, not the path",
                        "RESIDUAL", start52.sections[1].title.c_str());
        bool gold = false;
        for (int e = 0; e < start52.edgeCount; ++e) {
            if (start52.estate[e] == VisState::CURRENT) {
                gold = true;
            }
        }
        runner.checkBool("missionB", "start52NoGold", "path is not highlighted",
                         false, gold);
        m52->run();
        LevelView view;
        m52->view(view);
        runner.checkInt("missionB", "run52Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run52Stars", "three", 3, view.stars);
        delete m52;
    }
}
