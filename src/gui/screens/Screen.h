#pragma once
#include "game/MissionApi.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

struct ScreenId {
    static constexpr int STAY = -1;
    static constexpr int MENU = 0;
    static constexpr int INSTRUCTIONS = 1;
    static constexpr int MAP = 2;
    static constexpr int LEVEL = 3;
    static constexpr int RESULT = 4;
    static constexpr int SANDBOX = 5;
    static constexpr int QUIT = 6;
    static constexpr int COUNT = 7;
};

struct GameState {
    int currentAct;
    int currentLevel;
    int starsByLevel[10];
    bool unlocked[10];
    LevelView lastResult;
    bool hasResult;
    bool implemented[10];
    float mapTime;

    GameState()
        : currentAct(1), currentLevel(1), starsByLevel{}, unlocked{}, lastResult(),
          hasResult(false), implemented{}, mapTime(0.0f) {
        // Unlock implemented campaign slots so Track B levels are reachable
        // while Acts 1.2 / 2 / 4 missions are still missing.
        unlocked[0] = true; // 1.1
        unlocked[4] = true; // 3.1
        unlocked[5] = true; // 3.2
        unlocked[8] = true; // 5.1
        unlocked[9] = true; // 5.2
        implemented[0] = true;
        implemented[4] = true;
        implemented[5] = true;
        implemented[8] = true;
        implemented[9] = true;
        lastResult.clear();
    }

    static int campaignIndex(int act, int level) {
        if (act < 1 || act > 5 || level < 1 || level > 2) {
            return -1;
        }
        return (act - 1) * 2 + (level - 1);
    }

    void unlockNext(int index) {
        for (int i = index + 1; i < 10; ++i) {
            if (implemented[i]) {
                unlocked[i] = true;
                return;
            }
        }
    }

    void unlockImplemented() {
        for (int i = 0; i < 10; ++i) {
            if (implemented[i]) {
                unlocked[i] = true;
            }
        }
    }

    void recordStars(int index, int stars) {
        if (index < 0 || index >= 10) {
            return;
        }
        if (stars > starsByLevel[index]) {
            starsByLevel[index] = stars;
        }
        if (stars >= 1) {
            unlockNext(index);
        }
    }
};

class Screen {
public:
    virtual ~Screen() {}

    virtual void handleEvent(const sf::Event& event, GameState& state) = 0;
    virtual void update(float dt, GameState& state) = 0;
    virtual void draw(sf::RenderWindow& window, const GameState& state) = 0;
    virtual int nextScreen() const = 0;
    virtual void onEnter(GameState&) {}
};
