#include "game/ScoreManager.h"

void ScoreManager::init(int modeIn, int referenceCost, int mistakeBudget, int mistakePenalty) {
    mode = modeIn;
    reference = referenceCost < 0 ? 0 : referenceCost;
    budget = mistakeBudget < 1 ? 1 : mistakeBudget;
    penalty = mistakePenalty < 0 ? 0 : mistakePenalty;
    heatValue = 0;
    mistakeCount = 0;
    capacityValue = mode == ScoreMode::ROUTE ? (3 * reference + 1) / 2 + 2 : 0;
}

void ScoreManager::addRouteHeat(int n) {
    if (n > 0) {
        heatValue += n;
    }
}

void ScoreManager::addMistake() {
    mistakeCount++;
    if (mode == ScoreMode::ROUTE) {
        heatValue += penalty;
    }
}

bool ScoreManager::isFailed() const {
    if (mode == ScoreMode::ROUTE) {
        return heatValue >= capacityValue;
    }
    return mistakeCount >= budget;
}

int ScoreManager::stars(bool valid, int cost) const {
    if (!valid || isFailed()) {
        return 0;
    }
    if (mode == ScoreMode::ROUTE) {
        if (cost <= reference && mistakeCount == 0) {
            return 3;
        }
        if (4 * cost <= 5 * reference && mistakeCount <= 1) {
            return 2;
        }
        return 1;
    }
    if (mistakeCount == 0) {
        return 3;
    }
    if (mistakeCount <= 1) {
        return 2;
    }
    return 1;
}

int ScoreManager::heat() const {
    return heatValue;
}

int ScoreManager::capacity() const {
    return capacityValue;
}

int ScoreManager::mistakes() const {
    return mistakeCount;
}