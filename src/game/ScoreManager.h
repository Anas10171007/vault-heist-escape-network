#pragma once

struct ScoreMode {
    static constexpr int ROUTE = 0;
    static constexpr int SELECTION = 1;
};

class ScoreManager {
public:
    void init(int mode, int referenceCost, int mistakeBudget, int mistakePenalty);
    void addRouteHeat(int n);
    void addMistake();
    bool isFailed() const;
    int stars(bool valid, int cost) const;
    int heat() const;
    int capacity() const;
    int mistakes() const;
private:
    int mode = 0;
    int reference = 0;
    int budget = 0;
    int penalty = 1;
    int heatValue = 0;
    int capacityValue = 0;
    int mistakeCount = 0;
};