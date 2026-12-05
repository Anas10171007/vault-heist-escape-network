#include "game/AnimationController.h"
#include "game/MissionApi.h"
#include "../harness/TestRunner.h"
#include "tests.h"

#include <string>

void runAnimationTests(TestRunner& runner) {
    struct FakeMission : Mission {
        int steps;
        int finishAfter;
        int statusValue;
        int restartCount;

        explicit FakeMission(int finishAfterIn)
            : steps(0), finishAfter(finishAfterIn),
              statusValue(MissionStatus::PLAYING), restartCount(0) {
        }

        void onVertexClick(int v) override {
            (void)v;
        }

        void onEdgeClick(int e) override {
            (void)e;
        }

        void onChoice(int c) override {
            (void)c;
        }

        void step() override {
            if (statusValue != MissionStatus::PLAYING) {
                return;
            }
            ++steps;
            if (steps >= finishAfter) {
                statusValue = MissionStatus::SUCCESS;
            }
        }

        void run() override {
            while (statusValue == MissionStatus::PLAYING) {
                step();
            }
        }

        void restart() override {
            ++restartCount;
            steps = 0;
            statusValue = MissionStatus::PLAYING;
        }

        void view(LevelView& out) const override {
            out.clear();
        }

        int status() const override {
            return statusValue;
        }
    };

    FakeMission paused(100);
    AnimationController controller;
    controller.attach(&paused);
    runner.checkBool("animation", "defaultSpeed", "2", true,
                     controller.speed() == 2.0f);
    runner.checkBool("animation", "defaultPaused", "false", false,
                     controller.isPlaying());
    controller.update(1.0f);
    runner.checkInt("animation", "pausedSteps", "none", 0, paused.steps);
    controller.play();
    runner.checkBool("animation", "playingAfterPlay", "true", true,
                     controller.isPlaying());
    controller.update(1.0f);
    runner.checkInt("animation", "twoSteps", "two", 2, paused.steps);

    FakeMission carried(100);
    AnimationController carryController;
    carryController.attach(&carried);
    carryController.play();
    carryController.update(0.4f);
    runner.checkInt("animation", "carryFirst", "none", 0, carried.steps);
    carryController.update(0.1f);
    runner.checkInt("animation", "carrySecond", "one", 1, carried.steps);

    FakeMission fast(100);
    AnimationController fastController;
    fastController.attach(&fast);
    fastController.setSpeed(8.0f);
    runner.checkBool("animation", "speedEight", "8", true,
                     fastController.speed() == 8.0f);
    fastController.play();
    fastController.update(1.0f);
    runner.checkInt("animation", "eightSteps", "eight", 8, fast.steps);

    FakeMission finishing(3);
    AnimationController finishController;
    finishController.attach(&finishing);
    finishController.setSpeed(8.0f);
    finishController.play();
    finishController.update(1.0f);
    runner.checkInt("animation", "finishSteps", "three", 3, finishing.steps);
    runner.checkBool("animation", "finishPaused", "false", false,
                     finishController.isPlaying());

    FakeMission single(100);
    AnimationController singleController;
    singleController.attach(&single);
    singleController.stepOnce();
    runner.checkInt("animation", "stepOncePaused", "one", 1, single.steps);
    runner.checkBool("animation", "stepOnceStillPaused", "false", false,
                     singleController.isPlaying());

    FakeMission done(1);
    AnimationController doneController;
    doneController.attach(&done);
    doneController.stepOnce();
    doneController.stepOnce();
    runner.checkInt("animation", "stepOnceAfterFinish", "one", 1, done.steps);
    runner.checkBool("animation", "stepOnceAfterFinishStatus", "success", true,
                     done.status() == MissionStatus::SUCCESS);

    FakeMission restarted(100);
    AnimationController restartController;
    restartController.attach(&restarted);
    restartController.play();
    restartController.update(1.0f);
    restartController.restart();
    runner.checkInt("animation", "restartCount", "one", 1, restarted.restartCount);
    runner.checkBool("animation", "restartPaused", "false", false,
                     restartController.isPlaying());
    runner.checkInt("animation", "restartSteps", "none", 0, restarted.steps);
    runner.checkBool("animation", "restartStatus", "playing", true,
                     restarted.status() == MissionStatus::PLAYING);

    FakeMission speeds(100);
    AnimationController speedController;
    speedController.attach(&speeds);
    speedController.faster();
    runner.checkBool("animation", "fasterFour", "4", true,
                     speedController.speed() == 4.0f);
    speedController.faster();
    runner.checkBool("animation", "fasterEight", "8", true,
                     speedController.speed() == 8.0f);
    speedController.faster();
    runner.checkBool("animation", "fasterClamped", "8", true,
                     speedController.speed() == 8.0f);
    speedController.slower();
    runner.checkBool("animation", "slowerFour", "4", true,
                     speedController.speed() == 4.0f);
    speedController.slower();
    runner.checkBool("animation", "slowerTwo", "2", true,
                     speedController.speed() == 2.0f);
    speedController.slower();
    runner.checkBool("animation", "slowerOne", "1", true,
                     speedController.speed() == 1.0f);
    speedController.slower();
    runner.checkBool("animation", "slowerHalf", "0.5", true,
                     speedController.speed() == 0.5f);
    speedController.slower();
    runner.checkBool("animation", "slowerClamped", "0.5", true,
                     speedController.speed() == 0.5f);

    FakeMission toggled(100);
    AnimationController toggleController;
    toggleController.attach(&toggled);
    toggleController.toggle();
    runner.checkBool("animation", "toggleOn", "true", true,
                     toggleController.isPlaying());
    toggleController.toggle();
    runner.checkBool("animation", "toggleOff", "false", false,
                     toggleController.isPlaying());

    AnimationController empty;
    empty.attach(nullptr);
    empty.play();
    empty.update(1.0f);
    empty.stepOnce();
    runner.checkBool("animation", "nullSafe", "false", false,
                     empty.isPlaying());
    runner.checkBool("animation", "nullSpeed", "2", true,
                     empty.speed() == 2.0f);

    FakeMission stepped(5);
    FakeMission played(5);
    AnimationController steppedController;
    AnimationController playedController;
    steppedController.attach(&stepped);
    playedController.attach(&played);
    for (int i = 0; i < 5; ++i) {
        steppedController.stepOnce();
    }
    playedController.play();
    playedController.update(10.0f);
    runner.checkInt("animation", "equivalenceSteps", "five", 5, stepped.steps);
    runner.checkInt("animation", "equivalencePlayedSteps", "five", 5,
                    played.steps);
    runner.checkBool("animation", "equivalenceStatus", "success", true,
                     stepped.status() == played.status());
    runner.checkBool("animation", "equivalencePlaying", "false", false,
                     playedController.isPlaying());
}
