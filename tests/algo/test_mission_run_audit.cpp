#include "../harness/TestRunner.h"
#include "tests.h"

#include "game/MissionApi.h"
#include "game/MissionBase.h"
#include "game/MissionFactory.h"

#include <string>

// Smoke-audit: every campaign mission must Finish SUCCESS with 0 mistakes on Run.
void runMissionRunAuditTests(TestRunner& runner) {
    const char* suite = "runAudit";
    const int acts[10] = {1, 1, 2, 2, 3, 3, 4, 4, 5, 5};
    const int levels[10] = {1, 2, 1, 2, 1, 2, 1, 2, 1, 2};
    for (int i = 0; i < 10; ++i) {
        const int act = acts[i];
        const int level = levels[i];
        const std::string tag =
            std::to_string(act) + "." + std::to_string(level);
        std::string message;
        MissionBase* mission = MissionFactory::create(act, level, message);
        runner.checkBool(suite, "create", tag.c_str(), true, mission != nullptr);
        if (mission == nullptr) {
            continue;
        }
        mission->run();
        LevelView view;
        mission->view(view);
        runner.checkInt(suite, "status", tag.c_str(), MissionStatus::SUCCESS,
                        view.status);
        runner.checkInt(suite, "mistakes", tag.c_str(), 0, view.mistakes);
        runner.checkInt(suite, "stars", tag.c_str(), 3, view.stars);
        delete mission;
    }
}
