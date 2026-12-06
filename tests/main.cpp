#include "harness/TestRunner.h"

#include "algo/tests.h"

#include <cstring>

int main(int argc, char** argv) {
    TestRunner runner;
    runUnionFindSortTests(runner);
    runUtilTests(runner);
    runCoreTests(runner);
    runJsonLevelTests(runner);
    runAlgoATests(runner);
    runAlgoBTests(runner);
    runDijkstraMissionTests(runner);
    runMission1_1Tests(runner);
    runMission2_1_1_2Tests(runner);
    runNewMissionTests(runner);
    runFeaturesTests(runner);
    runRandomTests(runner);
    runAuditEdgeTests(runner);
    runMissionBTests(runner);
    runMissionRunAuditTests(runner);
    runAnimationTests(runner);
    if (argc > 1 && std::strcmp(argv[1], "--prove-fail") == 0) {
        runner.checkInt("demo", "prove-fail", "intentional", 1, 2);
    }
    runner.writeReport("tests/TEST_REPORT.md");
    return runner.summary();
}
