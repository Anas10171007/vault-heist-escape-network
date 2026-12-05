#pragma once

#include "game/MissionApi.h"

class AnimationController {
public:
    AnimationController()
        : missionPtr(nullptr), playing(false), speedValue(2.0f),
          accumulator(0.0f) {
    }

    void attach(Mission* mission) {
        missionPtr = mission;
        playing = false;
        accumulator = 0.0f;
    }

    void play() {
        if (missionPtr != nullptr &&
            missionPtr->status() == MissionStatus::PLAYING) {
            if (!playing) {
                accumulator = 0.0f;
            }
            playing = true;
        }
    }

    void pause() {
        playing = false;
    }

    void toggle() {
        if (playing) {
            pause();
        } else {
            play();
        }
    }

    bool isPlaying() const {
        return playing;
    }

    void stepOnce() {
        if (missionPtr != nullptr &&
            missionPtr->status() == MissionStatus::PLAYING) {
            missionPtr->step();
        }
    }

    void restart() {
        if (missionPtr != nullptr) {
            missionPtr->restart();
        }
        playing = false;
        accumulator = 0.0f;
    }

    void setSpeed(float speed) {
        int best = 0;
        float bestDistance = speed - SPEEDS[0];
        if (bestDistance < 0.0f) {
            bestDistance = -bestDistance;
        }
        for (int i = 1; i < SPEED_COUNT; ++i) {
            float distance = speed - SPEEDS[i];
            if (distance < 0.0f) {
                distance = -distance;
            }
            if (distance < bestDistance) {
                best = i;
                bestDistance = distance;
            }
        }
        speedValue = SPEEDS[best];
    }

    float speed() const {
        return speedValue;
    }

    void faster() {
        int index = speedIndex();
        if (index < SPEED_COUNT - 1) {
            ++index;
        }
        speedValue = SPEEDS[index];
    }

    void slower() {
        int index = speedIndex();
        if (index > 0) {
            --index;
        }
        speedValue = SPEEDS[index];
    }

    void update(float dt) {
        if (missionPtr == nullptr || dt <= 0.0f) {
            return;
        }
        accumulator += dt;
        if (!playing) {
            return;
        }
        const float interval = 1.0f / speedValue;
        while (accumulator >= interval &&
               missionPtr->status() == MissionStatus::PLAYING) {
            missionPtr->step();
            accumulator -= interval;
        }
        if (missionPtr->status() != MissionStatus::PLAYING) {
            playing = false;
        }
    }

private:
    static constexpr int SPEED_COUNT = 5;
    static constexpr float SPEEDS[SPEED_COUNT] = {
        0.5f, 1.0f, 2.0f, 4.0f, 8.0f
    };

    int speedIndex() const {
        for (int i = 0; i < SPEED_COUNT; ++i) {
            if (speedValue == SPEEDS[i]) {
                return i;
            }
        }
        return 2;
    }

    Mission* missionPtr;
    bool playing;
    float speedValue;
    float accumulator;
};
