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
        m51->run();
        LevelView view;
        m51->view(view);
        runner.checkInt("missionB", "run51Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run51Stars", "three", 3, view.stars);
        delete m51;
    }

    MissionBase* m52 = MissionFactory::create(5, 2, message);
    runner.checkBool("missionB", "factory52", "5.2", true, m52 != nullptr);
    if (m52 != nullptr) {
        m52->run();
        LevelView view;
        m52->view(view);
        runner.checkInt("missionB", "run52Status", "success", MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt("missionB", "run52Stars", "three", 3, view.stars);
        delete m52;
    }
}
