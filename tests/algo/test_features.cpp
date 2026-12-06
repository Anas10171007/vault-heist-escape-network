#include "../harness/TestRunner.h"
#include "tests.h"

#include "game/MissionBase.h"
#include "game/MissionFactory.h"
#include "game/MissionApi.h"

#include <string>

namespace {

void checkHintAndComplexity(TestRunner& runner, int act, int level,
                            const char* expectedHint,
                            const char* expectedComplexity) {
    const char* suite = "features";
    const std::string id = std::to_string(act) + "." + std::to_string(level);
    std::string message;
    MissionBase* mission = MissionFactory::create(act, level, message);
    if (mission == nullptr) {
        runner.checkStr(suite, ("create" + id).c_str(), id.c_str(), "ok",
                        message.c_str());
        return;
    }
    LevelView before;
    mission->view(before);
    const std::string hint = mission->hint();
    LevelView after;
    mission->view(after);
    runner.checkBool(suite, ("hintNonEmpty" + id).c_str(), "model text", true,
                     !hint.empty());
    if (expectedHint != nullptr) {
        runner.checkStr(suite, ("hintText" + id).c_str(), "first move",
                        expectedHint, hint.c_str());
    }
    runner.checkInt(suite, ("hintMistake" + id).c_str(), "one mistake",
                    before.mistakes + 1, after.mistakes);
    runner.checkInt(suite, ("hintStatus" + id).c_str(), "still playing",
                    MissionStatus::PLAYING, after.status);
    runner.checkStr(suite, ("hintMessage" + id).c_str(), "shown", hint.c_str(),
                    after.message.c_str());
    runner.checkStr(suite, ("complexity" + id).c_str(), "result note",
                    expectedComplexity, after.complexity.c_str());
    delete mission;
}

}  // namespace

void runFeaturesTests(TestRunner& runner) {
    checkHintAndComplexity(runner, 1, 1, nullptr,
                           "O(V + E) adjacency lists");
    checkHintAndComplexity(runner, 1, 2, "Click A",
                           "O(V + E) adjacency lists");
    checkHintAndComplexity(runner, 2, 1, "Click A",
                           "O((V + E) log V) binary heap");
    checkHintAndComplexity(runner, 2, 2, "Click edge A-B",
                           "O(VE) adjacency lists");
    checkHintAndComplexity(runner, 4, 1, "Click A",
                           "O(V + E) adjacency lists");
    checkHintAndComplexity(runner, 4, 2, "Click B for group B",
                           "O(V + E) adjacency lists");
}
